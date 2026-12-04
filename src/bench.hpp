#pragma once

#include <cstddef>
#include <iosfwd>

namespace matmul {

/** @brief Times both backends on random m x k and k x n matrices and prints CSV rows.
 *  @param out Stream the rows are printed to.
 *  @param m Rows of the left matrix.
 *  @param k Columns of the left matrix and rows of the right one.
 *  @param n Columns of the right matrix. */
void runBench(std::ostream& out, std::size_t m, std::size_t k, std::size_t n);

}
