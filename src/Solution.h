// FROZEN CONTRACT FILE: do not change without PM approval (see AGENTS.md, "Changing the contract").
#pragma once

#include <cstddef>
#include <vector>

namespace dcsim {

/// The solved circuit. Plain data: produced by Simulator, read by Component, Checks and Reporter.
struct Solution {
    /// Index = node number. nodeVoltages[0] is ground and is always 0.0.
    std::vector<double> nodeVoltages;

    /// Index = voltage-source index (the order the sources were added to the Circuit).
    /// Value = current through the source from its + node to its - node, in amps.
    /// A source that is delivering power therefore has a NEGATIVE value.
    std::vector<double> sourceCurrents;

    /// Voltage of one node. Throws std::out_of_range for an unknown node.
    double voltage(int node) const { return nodeVoltages.at(static_cast<std::size_t>(node)); }

    /// V(nodeA) - V(nodeB).
    double voltageAcross(int nodeA, int nodeB) const { return voltage(nodeA) - voltage(nodeB); }

    /// Current through one voltage source. Throws std::out_of_range for an unknown index.
    double sourceCurrent(int sourceIndex) const {
        return sourceCurrents.at(static_cast<std::size_t>(sourceIndex));
    }
};

}  // namespace dcsim
