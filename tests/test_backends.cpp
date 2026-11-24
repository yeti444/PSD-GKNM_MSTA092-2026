#include "multiplier.hpp"

#include <gtest/gtest.h>

#include <cstddef>

using matmul::Matrix;

TEST(Backends, NativeMatchesEigen) {
    const auto native = matmul::makeMultiplier("native");
    const auto eigen = matmul::makeMultiplier("eigen");

    const std::size_t shapes[][3] = {{1, 1, 1}, {7, 3, 5}, {64, 64, 64}, {100, 37, 80}};
    unsigned seed = 1;
    for (const auto& s : shapes) {
        const Matrix a = matmul::randomMatrix(s[0], s[1], seed++);
        const Matrix b = matmul::randomMatrix(s[1], s[2], seed++);
        const Matrix expected = eigen->multiply(a, b);
        const Matrix actual = native->multiply(a, b);
        for (std::size_t i = 0; i < s[0]; ++i) {
            for (std::size_t j = 0; j < s[2]; ++j) {
                EXPECT_NEAR(actual(i, j), expected(i, j), 1e-12);
            }
        }
    }
}
