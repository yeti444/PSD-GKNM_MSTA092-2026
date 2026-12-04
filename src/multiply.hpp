#pragma once

#include "matrix.hpp"

namespace matmul {

/** @brief Checks that a * b is defined.
 *  @param a Left operand.
 *  @param b Right operand.
 *  @throws std::invalid_argument unless a.cols() == b.rows(). */
void checkCompatible(const Matrix& a, const Matrix& b);

/** @brief Computes a * b with B transposed first and the sum kept in a register.
 *  @param a Left operand.
 *  @param b Right operand.
 *  @return The product, an a.rows() x b.cols() matrix.
 *  @throws std::invalid_argument if the sizes do not match. */
Matrix multiply(const Matrix& a, const Matrix& b);

}
