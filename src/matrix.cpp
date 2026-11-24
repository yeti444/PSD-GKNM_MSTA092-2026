#include "matrix.hpp"

#include <random>
#include <stdexcept>

namespace matmul {

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols, 0.0) {}

Matrix::Matrix(std::initializer_list<std::initializer_list<double>> rows)
    : Matrix(rows.size(), rows.size() == 0 ? 0 : rows.begin()->size()) {
    std::size_t r = 0;
    for (const auto& row : rows) {
        if (row.size() != cols_) {
            throw std::invalid_argument("all rows must have the same length");
        }
        std::size_t c = 0;
        for (double value : row) {
            (*this)(r, c++) = value;
        }
        ++r;
    }
}

bool Matrix::operator==(const Matrix& other) const {
    return rows_ == other.rows_ && cols_ == other.cols_ && data_ == other.data_;
}

Matrix randomMatrix(std::size_t rows, std::size_t cols, unsigned seed) {
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> dist(-1.0, 1.0);
    Matrix m(rows, cols);
    for (std::size_t i = 0; i < rows * cols; ++i) {
        m.data()[i] = dist(gen);
    }
    return m;
}

}
