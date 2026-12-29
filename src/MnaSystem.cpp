// Owner: briefs/07-mna-system.md
// Turns the components' "stamps" into the equation system A * x = b (Modified Nodal Analysis).
#include "MnaSystem.h"

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>

namespace dcsim {
namespace {

// The row (and column) of a node, or nothing for ground, which has no equation of its own.
std::optional<std::size_t> nodeRow(int node, int nodeCount) {
    if (node < 0 || node > nodeCount) {
        throw std::out_of_range("MnaSystem: node " + std::to_string(node) + " is outside 0 to " +
                                std::to_string(nodeCount));
    }
    if (node == 0) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(node - 1);
}

}  // namespace

MnaSystem::MnaSystem(int nonGroundNodeCount, int voltageSourceCount)
    : nodeCount_(nonGroundNodeCount), sourceCount_(voltageSourceCount), matrix_(0, 0) {
    // Check before sizing: a negative count would turn into a huge unsigned size.
    if (nodeCount_ < 0 || sourceCount_ < 0) {
        throw std::invalid_argument("MnaSystem: node and source counts cannot be negative");
    }
    const auto unknowns = static_cast<std::size_t>(size());
    matrix_ = Matrix(unknowns, unknowns);
    rhs_.assign(unknowns, 0.0);
}

void MnaSystem::stampConductance(int nodeA, int nodeB, double siemens) {
    // Look up both rows first, so a bad node number leaves the system untouched.
    const auto a = nodeRow(nodeA, nodeCount_);
    const auto b = nodeRow(nodeB, nodeCount_);
    if (a) {
        matrix_.add(*a, *a, siemens);
    }
    if (b) {
        matrix_.add(*b, *b, siemens);
    }
    if (a && b) {
        matrix_.add(*a, *b, -siemens);
        matrix_.add(*b, *a, -siemens);
    }
}

void MnaSystem::stampCurrentSource(int fromNode, int toNode, double amps) {
    const auto from = nodeRow(fromNode, nodeCount_);
    const auto to = nodeRow(toNode, nodeCount_);
    // The right-hand side holds the current injected INTO each node.
    if (from) {
        rhs_[*from] -= amps;
    }
    if (to) {
        rhs_[*to] += amps;
    }
}

void MnaSystem::stampVoltageSource(int plusNode, int minusNode, int sourceIndex, double volts) {
    const auto plus = nodeRow(plusNode, nodeCount_);
    const auto minus = nodeRow(minusNode, nodeCount_);
    if (sourceIndex < 0 || sourceIndex >= sourceCount_) {
        throw std::out_of_range("MnaSystem: there is no voltage source with index " +
                                std::to_string(sourceIndex));
    }
    // Each source adds one unknown (its current) and one equation: V(plus) - V(minus) = volts.
    const auto row = static_cast<std::size_t>(nodeCount_ + sourceIndex);
    if (plus) {
        matrix_.add(*plus, row, 1.0);
        matrix_.add(row, *plus, 1.0);
    }
    if (minus) {
        matrix_.add(*minus, row, -1.0);
        matrix_.add(row, *minus, -1.0);
    }
    rhs_[row] = volts;
}

Solution MnaSystem::toSolution(const std::vector<double>& x) const {
    if (x.size() != static_cast<std::size_t>(size())) {
        throw std::invalid_argument("MnaSystem::toSolution: expected " + std::to_string(size()) +
                                    " values, got " + std::to_string(x.size()));
    }
    // x is [node voltages | source currents]; ground is added back at the front.
    const auto firstCurrent = x.begin() + nodeCount_;
    Solution solution;
    solution.nodeVoltages.push_back(0.0);
    solution.nodeVoltages.insert(solution.nodeVoltages.end(), x.begin(), firstCurrent);
    solution.sourceCurrents.assign(firstCurrent, x.end());
    return solution;
}

}  // namespace dcsim
