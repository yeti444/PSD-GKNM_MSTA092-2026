#pragma once

#include "matrix.hpp"

namespace matmul {

void checkCompatible(const Matrix& a, const Matrix& b);
Matrix multiply(const Matrix& a, const Matrix& b);

}
