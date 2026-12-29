// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Owner: briefs/06-linear-solver.md
#pragma once

#include <vector>

#include "Matrix.h"

namespace dcsim {

/// Solves A * x = b with Gaussian elimination and partial pivoting.
class LinearSolver {
public:
    LinearSolver() = delete;

    /// A pivot smaller than this (in absolute value) means the system is singular.
    static constexpr double kPivotTolerance = 1e-12;

    /// Returns x. The arguments are taken BY VALUE on purpose: the solver is free to modify its
    /// own copies and the caller's matrix stays untouched.
    ///
    /// Throws std::invalid_argument if `a` is not square or b.size() != a.rows().
    /// Throws SimulationError, with a message containing "cannot be solved" and "singular",
    /// if the system has no unique solution.
    static std::vector<double> solve(Matrix a, std::vector<double> b);
};

}  // namespace dcsim
