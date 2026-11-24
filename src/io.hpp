#pragma once

#include "matrix.hpp"

#include <iosfwd>

namespace matmul {

Matrix readMatrix(std::istream& in);
void writeMatrix(std::ostream& out, const Matrix& m);

}
