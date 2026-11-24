#include "multiply.hpp"

#include <stdexcept>
#include <string>
#include <vector>

namespace matmul {

void checkCompatible(const Matrix& a, const Matrix& b) {
    if (a.cols() != b.rows()) {
        throw std::invalid_argument("cannot multiply " + std::to_string(a.rows()) + "x" +
                                    std::to_string(a.cols()) + " by " + std::to_string(b.rows()) +
                                    "x" + std::to_string(b.cols()));
    }
}

Matrix multiply(const Matrix& a, const Matrix& b) {
    checkCompatible(a, b);

    const std::size_t m = a.rows();
    const std::size_t k = a.cols();
    const std::size_t n = b.cols();

    std::vector<double> bt(n * k);
    for (std::size_t p = 0; p < k; ++p) {
        for (std::size_t j = 0; j < n; ++j) {
            bt[j * k + p] = b(p, j);
        }
    }

    Matrix c(m, n);
    const double* __restrict ap = a.data();
    const double* __restrict btp = bt.data();
    double* __restrict cp = c.data();

    for (std::size_t i = 0; i < m; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            double sum = 0.0;
            for (std::size_t p = 0; p < k; ++p) {
                sum += ap[i * k + p] * btp[j * k + p];
            }
            cp[i * n + j] = sum;
        }
    }
    return c;
}

}
