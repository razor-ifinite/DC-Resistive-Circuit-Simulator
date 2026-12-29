// Owner: briefs/06-linear-solver.md
// Solves A * x = b by Gaussian elimination with partial pivoting, then back-substitution.
#include "LinearSolver.h"

#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

#include "SimulationError.h"

namespace dcsim {
namespace {

// The row, from `col` downwards, whose entry in column `col` has the largest size.
std::size_t findPivotRow(const Matrix& a, std::size_t col) {
    std::size_t pivotRow = col;
    for (std::size_t row = col + 1; row < a.rows(); ++row) {
        if (std::fabs(a(row, col)) > std::fabs(a(pivotRow, col))) {
            pivotRow = row;
        }
    }
    return pivotRow;
}

// Makes every entry below the pivot zero, doing the same operation to b.
void eliminateBelow(Matrix& a, std::vector<double>& b, std::size_t pivot) {
    for (std::size_t row = pivot + 1; row < a.rows(); ++row) {
        const double factor = a(row, pivot) / a(pivot, pivot);
        for (std::size_t col = pivot; col < a.cols(); ++col) {
            a(row, col) -= factor * a(pivot, col);
        }
        b[row] -= factor * b[pivot];
    }
}

// Solves an upper-triangular system, starting from the last row.
std::vector<double> backSubstitute(const Matrix& a, const std::vector<double>& b) {
    std::vector<double> x(b.size(), 0.0);
    for (std::size_t row = b.size(); row-- > 0;) {
        double remainder = b[row];
        for (std::size_t col = row + 1; col < a.cols(); ++col) {
            remainder -= a(row, col) * x[col];
        }
        x[row] = remainder / a(row, row);
    }
    return x;
}

}  // namespace

std::vector<double> LinearSolver::solve(Matrix a, std::vector<double> b) {
    if (a.rows() != a.cols() || b.size() != a.rows()) {
        throw std::invalid_argument(
            "LinearSolver::solve: the matrix must be square and match the size of b");
    }
    for (std::size_t col = 0; col < a.cols(); ++col) {
        // Partial pivoting: dividing by the largest entry keeps rounding errors small.
        const std::size_t pivotRow = findPivotRow(a, col);
        if (std::fabs(a(pivotRow, col)) < kPivotTolerance) {
            throw SimulationError(
                "circuit cannot be solved: the equations are singular (check for open circuits, "
                "loops of voltage sources, or parts of the circuit that are not connected)");
        }
        a.swapRows(col, pivotRow);
        std::swap(b[col], b[pivotRow]);
        eliminateBelow(a, b, col);
    }
    return backSubstitute(a, b);
}

}  // namespace dcsim
