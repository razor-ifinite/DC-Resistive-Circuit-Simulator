// FROZEN CONTRACT FILE: do not change public members without PM approval (see AGENTS.md).
// Written by the PM's skeleton and already complete. Owner of its tests and any fixes:
// briefs/06-linear-solver.md
#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace dcsim {

/// A dense, row-major matrix of doubles. Every entry starts at zero.
class Matrix {
public:
    Matrix(std::size_t rows, std::size_t cols);

    std::size_t rows() const noexcept { return rows_; }
    std::size_t cols() const noexcept { return cols_; }

    /// Element access. Throws std::out_of_range if row or col is outside the matrix.
    double& operator()(std::size_t row, std::size_t col);
    double operator()(std::size_t row, std::size_t col) const;

    /// Adds `value` to one entry. Throws std::out_of_range like operator().
    void add(std::size_t row, std::size_t col, double value);

    /// Swaps two whole rows. Throws std::out_of_range for a bad row number.
    void swapRows(std::size_t rowA, std::size_t rowB);

    /// Returns this matrix times x. Throws std::invalid_argument if x.size() != cols().
    std::vector<double> multiply(const std::vector<double>& x) const;

    /// A readable grid, one row per line. For debugging and test failure messages.
    std::string toString() const;

private:
    std::size_t index(std::size_t row, std::size_t col) const;  // bounds-checked

    std::size_t rows_;
    std::size_t cols_;
    std::vector<double> data_;
};

}  // namespace dcsim
