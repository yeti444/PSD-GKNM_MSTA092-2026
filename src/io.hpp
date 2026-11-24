#pragma once

#include "matrix.hpp"

#include <iosfwd>

namespace matmul {

/** @brief Reads a matrix: a "rows cols" header, then the values row by row.
 *  @throws std::runtime_error on a bad header or missing values. */
Matrix readMatrix(std::istream& in);

/** @brief Writes a matrix in the same format readMatrix reads, with full double precision. */
void writeMatrix(std::ostream& out, const Matrix& m);

}
