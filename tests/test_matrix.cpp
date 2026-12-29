// Tests for Matrix (already implemented in the skeleton). Owner of further tests: brief 06.
#include <stdexcept>
#include <vector>

#include "Matrix.h"
#include "minitest.h"

using dcsim::Matrix;

TEST(matrix_starts_zero_filled) {
    Matrix m(2, 3);
    CHECK(m.rows() == 2);
    CHECK(m.cols() == 3);
    for (std::size_t r = 0; r < 2; ++r) {
        for (std::size_t c = 0; c < 3; ++c) {
            CHECK_NEAR(m(r, c), 0.0, 0.0);
        }
    }
}

TEST(matrix_add_accumulates) {
    Matrix m(2, 2);
    m.add(0, 1, 1.5);
    m.add(0, 1, 2.0);
    CHECK_NEAR(m(0, 1), 3.5, 1e-15);
    CHECK_NEAR(m(1, 0), 0.0, 0.0);
}

TEST(matrix_out_of_range_throws) {
    Matrix m(2, 2);
    CHECK_THROWS(m(2, 0), std::out_of_range);
    CHECK_THROWS(m(0, 2), std::out_of_range);
    CHECK_THROWS(m.add(5, 5, 1.0), std::out_of_range);
    CHECK_THROWS(m.swapRows(0, 2), std::out_of_range);
}

TEST(matrix_swap_rows) {
    Matrix m(2, 2);
    m(0, 0) = 1;
    m(0, 1) = 2;
    m(1, 0) = 3;
    m(1, 1) = 4;
    m.swapRows(0, 1);
    CHECK_NEAR(m(0, 0), 3, 0.0);
    CHECK_NEAR(m(0, 1), 4, 0.0);
    CHECK_NEAR(m(1, 0), 1, 0.0);
    CHECK_NEAR(m(1, 1), 2, 0.0);
}

TEST(matrix_multiply_vector) {
    Matrix m(2, 2);
    m(0, 0) = 1;
    m(0, 1) = 2;
    m(1, 0) = 3;
    m(1, 1) = 4;
    const std::vector<double> result = m.multiply({1.0, 1.0});
    CHECK(result.size() == 2);
    CHECK_NEAR(result[0], 3.0, 1e-15);
    CHECK_NEAR(result[1], 7.0, 1e-15);
    CHECK_THROWS(m.multiply({1.0}), std::invalid_argument);
}

TEST(matrix_swap_row_with_itself_changes_nothing) {
    Matrix m(2, 2);
    m(1, 0) = 7;
    m.swapRows(1, 1);
    CHECK_NEAR(m(1, 0), 7, 0.0);
}

TEST(matrix_multiply_non_square) {
    Matrix m(2, 3);
    m(0, 2) = 2;
    m(1, 0) = 3;
    const std::vector<double> result = m.multiply({1.0, 1.0, 4.0});
    CHECK(result.size() == 2);
    CHECK_NEAR(result[0], 8.0, 1e-15);
    CHECK_NEAR(result[1], 3.0, 1e-15);
}

TEST(matrix_to_string_shows_values) {
    Matrix m(1, 1);
    m(0, 0) = 42.5;
    CHECK(m.toString().find("42.5") != std::string::npos);
}
