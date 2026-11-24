#pragma once

#include "matrix.hpp"

namespace matmul {

/** @brief Throws std::invalid_argument unless a.cols() == b.rows(). */
void checkCompatible(const Matrix& a, const Matrix& b);

/** @brief Computes a * b with B transposed first and the sum kept in a register.
 *  @throws std::invalid_argument if the sizes do not match. */
Matrix multiply(const Matrix& a, const Matrix& b);

}
