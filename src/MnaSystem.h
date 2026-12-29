// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/07-mna-system.md
#pragma once

#include <vector>

#include "Matrix.h"
#include "MnaStamper.h"
#include "Solution.h"

namespace dcsim {

/// The equation system A * x = b built by Modified Nodal Analysis (docs/CONTRACT.md section 5).
///
/// Layout of the unknown vector x, with N = non-ground nodes and M = voltage sources:
///   x[0 .. N-1]     voltage of node 1 .. N         (node n lives at row/column n - 1)
///   x[N .. N+M-1]   current through voltage source 0 .. M-1   (source k lives at N + k)
class MnaSystem : public MnaStamper {
public:
    /// `nonGroundNodeCount` excludes ground. Throws std::invalid_argument for negative counts.
    MnaSystem(int nonGroundNodeCount, int voltageSourceCount);

    void stampConductance(int nodeA, int nodeB, double siemens) override;
    void stampCurrentSource(int fromNode, int toNode, double amps) override;
    void stampVoltageSource(int plusNode, int minusNode, int sourceIndex, double volts) override;

    /// N + M, the size of the square matrix.
    int size() const noexcept { return nodeCount_ + sourceCount_; }

    const Matrix& matrix() const noexcept { return matrix_; }
    const std::vector<double>& rhs() const noexcept { return rhs_; }

    /// Turns the solved vector x into a Solution (node 0 gets 0.0 volts).
    /// Throws std::invalid_argument if x.size() != size().
    Solution toSolution(const std::vector<double>& x) const;

private:
    int nodeCount_;    // N: non-ground nodes
    int sourceCount_;  // M: voltage sources
    Matrix matrix_;
    std::vector<double> rhs_;
};

}  // namespace dcsim
