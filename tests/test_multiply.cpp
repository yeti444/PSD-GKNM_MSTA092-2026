#include "multiply.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

using matmul::Matrix;
using matmul::multiply;

TEST(Multiply, HandCheckedProduct) {
    Matrix a{{1, 2, 3}, {4, 5, 6}};
    Matrix b{{7, 8}, {9, 10}, {11, 12}};
    EXPECT_EQ(multiply(a, b), (Matrix{{58, 64}, {139, 154}}));
}

TEST(Multiply, RejectsMismatchedSizes) {
    EXPECT_THROW(multiply(Matrix(2, 3), Matrix(2, 2)), std::invalid_argument);
}
