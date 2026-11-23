#include "io.hpp"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

using matmul::Matrix;

TEST(Io, WriteThenReadGivesSameMatrix) {
    Matrix m{{1.5, -2}, {3, 0.1}};
    std::stringstream s;
    matmul::writeMatrix(s, m);
    EXPECT_EQ(matmul::readMatrix(s), m);
}

TEST(Io, RejectsTruncatedInput) {
    std::istringstream s("2 2\n1 2 3");
    EXPECT_THROW(matmul::readMatrix(s), std::runtime_error);
}
