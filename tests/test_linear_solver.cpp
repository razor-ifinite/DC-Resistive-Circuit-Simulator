// Tests for LinearSolver. Owner: brief 06.
#include <cstddef>
#include <stdexcept>
#include <vector>

#include "LinearSolver.h"
#include "Matrix.h"
#include "SimulationError.h"
#include "minitest.h"

using dcsim::LinearSolver;
using dcsim::Matrix;
using dcsim::SimulationError;

namespace {

Matrix makeMatrix(const std::vector<std::vector<double>>& rows) {
    Matrix matrix(rows.size(), rows.size());
    for (std::size_t row = 0; row < rows.size(); ++row) {
        for (std::size_t col = 0; col < rows.size(); ++col) {
            matrix(row, col) = rows[row][col];
        }
    }
    return matrix;
}

// Solves, compares with the expected answer, and multiplies back to check A * x = b.
void checkSolution(const Matrix& a, const std::vector<double>& b,
                   const std::vector<double>& expected) {
    const std::vector<double> x = LinearSolver::solve(a, b);
    CHECK(x.size() == expected.size());
    if (x.size() != expected.size()) {
        return;
    }
    const std::vector<double> product = a.multiply(x);
    for (std::size_t i = 0; i < x.size(); ++i) {
        CHECK_NEAR(x[i], expected[i], 1e-9);
        CHECK_NEAR(product[i], b[i], 1e-9);
    }
}

void checkSingular(const Matrix& a) {
    const std::vector<double> b(a.rows(), 1.0);
    CHECK_THROWS_WITH(LinearSolver::solve(a, b), SimulationError, "cannot be solved");
    CHECK_THROWS_WITH(LinearSolver::solve(a, b), SimulationError, "singular");
}

}  // namespace

TEST(solver_solves_one_by_one) { checkSolution(makeMatrix({{4}}), {8}, {2}); }

TEST(solver_solves_two_by_two) { checkSolution(makeMatrix({{2, 1}, {1, 3}}), {5, 10}, {1, 3}); }

TEST(solver_solves_three_by_three) {
    checkSolution(makeMatrix({{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}}), {1, 1, 6}, {1, 2, 3});
}

TEST(solver_needs_row_swap_for_zero_on_the_diagonal) {
    checkSolution(makeMatrix({{0, 1}, {1, 0}}), {3, 2}, {2, 3});
}

TEST(solver_picks_the_largest_pivot) {
    // Exact answer: x0 = 1 / (1 - 1e-10), x1 = 2 - x0.
    const double x0 = 1.0 / (1.0 - 1e-10);
    checkSolution(makeMatrix({{1e-10, 1}, {1, 1}}), {1, 2}, {x0, 2.0 - x0});
}

TEST(solver_solves_the_voltage_divider_matrix) {
    checkSolution(makeMatrix({{0.01, -0.01, 1}, {-0.01, 0.015, 0}, {1, 0, 0}}), {0, 0, 10},
                  {10.0, 20.0 / 3.0, -1.0 / 30.0});
}

TEST(solver_solves_a_larger_diagonally_dominant_system) {
    const std::vector<double> expected = {1, 2, 3, 4, 5, 6};
    Matrix a(6, 6);
    std::vector<double> b(6, 0.0);
    for (std::size_t row = 0; row < 6; ++row) {
        for (std::size_t col = 0; col < 6; ++col) {
            a(row, col) = (row == col) ? 10.0 : 1.0;
            b[row] += a(row, col) * expected[col];
        }
    }
    checkSolution(a, b, expected);
}

TEST(solver_leaves_the_callers_matrix_untouched) {
    const Matrix a = makeMatrix({{0, 1}, {1, 1}});
    LinearSolver::solve(a, {1, 2});
    CHECK_NEAR(a(0, 0), 0.0, 0.0);
    CHECK_NEAR(a(0, 1), 1.0, 0.0);
    CHECK_NEAR(a(1, 0), 1.0, 0.0);
    CHECK_NEAR(a(1, 1), 1.0, 0.0);
}

TEST(solver_reports_singular_duplicate_rows) { checkSingular(makeMatrix({{1, 2}, {1, 2}})); }

TEST(solver_reports_singular_zero_row) { checkSingular(makeMatrix({{1, 2}, {0, 0}})); }

TEST(solver_reports_singular_zero_matrix) { checkSingular(Matrix(3, 3)); }

TEST(solver_rejects_non_square_matrix) {
    CHECK_THROWS(LinearSolver::solve(Matrix(2, 3), {1, 2}), std::invalid_argument);
}

TEST(solver_rejects_wrong_sized_vector) {
    CHECK_THROWS(LinearSolver::solve(Matrix(2, 2), {1}), std::invalid_argument);
}

TEST(solver_empty_system_returns_empty_vector) {
    CHECK(LinearSolver::solve(Matrix(0, 0), {}).empty());
}
