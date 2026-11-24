#pragma once

#include <cstddef>
#include <iosfwd>

namespace matmul {

void runBench(std::ostream& out, std::size_t m, std::size_t k, std::size_t n);

}
