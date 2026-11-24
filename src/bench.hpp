#pragma once

#include <cstddef>
#include <iosfwd>

namespace matmul {

/** @brief Times both backends on random m x k and k x n matrices and prints CSV rows. */
void runBench(std::ostream& out, std::size_t m, std::size_t k, std::size_t n);

}
