#include "matrix.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

using matmul::Matrix;

TEST(Matrix, BuildsFromRows) {
    Matrix m{{1, 2, 3}, {4, 5, 6}};
    EXPECT_EQ(m.rows(), 2u);
    EXPECT_EQ(m.cols(), 3u);
    EXPECT_EQ(m(0, 2), 3.0);
    EXPECT_EQ(m(1, 0), 4.0);
}

TEST(Matrix, RejectsRaggedRows) {
    EXPECT_THROW((Matrix{{1, 2}, {3}}), std::invalid_argument);
}
