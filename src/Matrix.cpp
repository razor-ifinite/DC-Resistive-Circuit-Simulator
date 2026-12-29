#include "Matrix.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace dcsim {

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols, 0.0) {}

std::size_t Matrix::index(std::size_t row, std::size_t col) const {
    if (row >= rows_ || col >= cols_) {
        throw std::out_of_range("Matrix index (" + std::to_string(row) + ", " +
                                std::to_string(col) + ") is outside a " + std::to_string(rows_) +
                                "x" + std::to_string(cols_) + " matrix");
    }
    return row * cols_ + col;
}

double& Matrix::operator()(std::size_t row, std::size_t col) { return data_[index(row, col)]; }

double Matrix::operator()(std::size_t row, std::size_t col) const {
    return data_[index(row, col)];
}

void Matrix::add(std::size_t row, std::size_t col, double value) {
    data_[index(row, col)] += value;
}

void Matrix::swapRows(std::size_t rowA, std::size_t rowB) {
    if (rowA >= rows_ || rowB >= rows_) {
        throw std::out_of_range("Matrix::swapRows: row number is outside the matrix");
    }
    if (rowA == rowB) {
        return;
    }
    for (std::size_t col = 0; col < cols_; ++col) {
        std::swap(data_[rowA * cols_ + col], data_[rowB * cols_ + col]);
    }
}

std::vector<double> Matrix::multiply(const std::vector<double>& x) const {
    if (x.size() != cols_) {
        throw std::invalid_argument("Matrix::multiply: vector length " +
                                    std::to_string(x.size()) + " does not match " +
                                    std::to_string(cols_) + " columns");
    }
    std::vector<double> result(rows_, 0.0);
    for (std::size_t row = 0; row < rows_; ++row) {
        for (std::size_t col = 0; col < cols_; ++col) {
            result[row] += data_[row * cols_ + col] * x[col];
        }
    }
    return result;
}

std::string Matrix::toString() const {
    std::ostringstream out;
    out << std::setprecision(6);
    for (std::size_t row = 0; row < rows_; ++row) {
        for (std::size_t col = 0; col < cols_; ++col) {
            out << std::setw(12) << data_[row * cols_ + col];
        }
        out << '\n';
    }
    return out.str();
}

}  // namespace dcsim
