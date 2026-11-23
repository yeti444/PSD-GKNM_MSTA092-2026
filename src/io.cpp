#include "io.hpp"

#include <iomanip>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>

namespace matmul {

Matrix readMatrix(std::istream& in) {
    std::size_t rows = 0;
    std::size_t cols = 0;
    if (!(in >> rows >> cols) || rows == 0 || cols == 0) {
        throw std::runtime_error("expected a 'rows cols' header with positive sizes");
    }

    Matrix m(rows, cols);
    const std::size_t count = rows * cols;
    for (std::size_t i = 0; i < count; ++i) {
        if (!(in >> m.data()[i])) {
            throw std::runtime_error("expected " + std::to_string(count) + " values, got " +
                                     std::to_string(i));
        }
    }
    return m;
}

void writeMatrix(std::ostream& out, const Matrix& m) {
    out << std::setprecision(std::numeric_limits<double>::max_digits10);
    out << m.rows() << ' ' << m.cols() << '\n';
    for (std::size_t r = 0; r < m.rows(); ++r) {
        for (std::size_t c = 0; c < m.cols(); ++c) {
            out << (c == 0 ? "" : " ") << m(r, c);
        }
        out << '\n';
    }
}

}
