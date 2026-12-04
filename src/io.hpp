#pragma once

#include "matrix.hpp"

#include <iosfwd>

namespace matmul {

/** @brief Reads a matrix: a "rows cols" header, then the values row by row.
 *  @param in Stream to read from.
 *  @return The matrix that was read.
 *  @throws std::runtime_error on a bad header or missing values. */
Matrix readMatrix(std::istream& in);

/** @brief Writes a matrix in the same format readMatrix reads, with full double precision.
 *  @param out Stream to write to.
 *  @param m The matrix to write. */
void writeMatrix(std::ostream& out, const Matrix& m);

}
