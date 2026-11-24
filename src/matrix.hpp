#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace matmul {

/** @brief Dense matrix of doubles, stored row-major in one contiguous buffer. */
class Matrix {
public:
    /** @brief Creates a rows x cols matrix filled with zeros. */
    Matrix(std::size_t rows, std::size_t cols);

    /** @brief Creates a matrix from rows, e.g. `Matrix{{1, 2}, {3, 4}}`.
     *  @throws std::invalid_argument if the rows have different lengths. */
    Matrix(std::initializer_list<std::initializer_list<double>> rows);

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }

    /** @brief Element at row r, column c, without bounds checking. */
    double& operator()(std::size_t r, std::size_t c) { return data_[r * cols_ + c]; }
    double operator()(std::size_t r, std::size_t c) const { return data_[r * cols_ + c]; }

    /** @brief Raw pointer to the row-major buffer. */
    double* data() { return data_.data(); }
    const double* data() const { return data_.data(); }

    /** @brief True if the shape and every value are exactly equal. */
    bool operator==(const Matrix& other) const;

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<double> data_;
};

/** @brief Matrix with uniform random values in [-1, 1]; the same seed gives the same matrix. */
Matrix randomMatrix(std::size_t rows, std::size_t cols, unsigned seed);

}
