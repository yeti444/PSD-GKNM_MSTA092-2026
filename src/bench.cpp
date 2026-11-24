#include "bench.hpp"

#include "multiplier.hpp"

#include <chrono>
#include <ostream>

namespace matmul {

void runBench(std::ostream& out, std::size_t m, std::size_t k, std::size_t n) {
    const Matrix a = randomMatrix(m, k, 1);
    const Matrix b = randomMatrix(k, n, 2);
    const double flops = 2.0 * static_cast<double>(m) * static_cast<double>(k) * static_cast<double>(n);

    out << "backend,m,k,n,seconds,gflops\n";
    for (const char* name : {"native", "eigen"}) {
        const auto multiplier = makeMultiplier(name);
        const auto start = std::chrono::steady_clock::now();
        multiplier->multiply(a, b);
        const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
        out << name << ',' << m << ',' << k << ',' << n << ',' << elapsed.count() << ','
            << flops / elapsed.count() / 1e9 << '\n';
    }
}

}
