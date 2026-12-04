#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace matmul {

/** @brief Dense matrix of doubles, stored row-major in one contiguous buffer. */
class Matrix {
public:
    /** @brief Creates a rows x cols matrix filled with zeros.
     *  @param rows Number of rows.
     *  @param cols Number of columns. */
    Matrix(std::size_t rows, std::size_t cols);

    /** @brief Creates a matrix from rows, e.g. `Matrix{{1, 2}, {3, 4}}`.
     *  @param rows The rows of the matrix, from top to bottom.
     *  @throws std::invalid_argument if the rows have different lengths. */
    Matrix(std::initializer_list<std::initializer_list<double>> rows);

    /** @brief Number of rows.
     *  @return The row count. */
    std::size_t rows() const { return rows_; }

    /** @brief Number of columns.
     *  @return The column count. */
    std::size_t cols() const { return cols_; }

    /** @brief Element at row r, column c, without bounds checking.
     *  @param r Row index, starting at 0.
     *  @param c Column index, starting at 0.
     *  @return Reference to the element. */
    double& operator()(std::size_t r, std::size_t c) { return data_[r * cols_ + c]; }

    /** @brief Element at row r, column c of a const matrix, without bounds checking.
     *  @param r Row index, starting at 0.
     *  @param c Column index, starting at 0.
     *  @return Value of the element. */
    double operator()(std::size_t r, std::size_t c) const { return data_[r * cols_ + c]; }

    /** @brief Raw pointer to the row-major buffer.
     *  @return Pointer to the first element. */
    double* data() { return data_.data(); }

    /** @brief Raw read-only pointer to the row-major buffer.
     *  @return Pointer to the first element. */
    const double* data() const { return data_.data(); }

    /** @brief Compares two matrices.
     *  @param other The matrix to compare with.
     *  @return True if the shape and every value are exactly equal. */
    bool operator==(const Matrix& other) const;

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<double> data_;
};

/** @brief Matrix with uniform random values in [-1, 1]; the same seed gives the same matrix.
 *  @param rows Number of rows.
 *  @param cols Number of columns.
 *  @param seed Seed of the random generator.
 *  @return The random rows x cols matrix. */
Matrix randomMatrix(std::size_t rows, std::size_t cols, unsigned seed);

}
