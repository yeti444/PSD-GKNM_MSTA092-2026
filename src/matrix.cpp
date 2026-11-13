#include "matrix.hpp"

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

}
