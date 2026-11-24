#include "multiplier.hpp"

#include "multiply.hpp"

#include <Eigen/Dense>

#include <stdexcept>

namespace matmul {

namespace {

class NativeMultiplier : public Multiplier {
public:
    Matrix multiply(const Matrix& a, const Matrix& b) const override {
        return matmul::multiply(a, b);
    }
};

using RowMajorMatrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;

Eigen::Map<const RowMajorMatrix> view(const Matrix& m) {
    return {m.data(), static_cast<Eigen::Index>(m.rows()), static_cast<Eigen::Index>(m.cols())};
}

class EigenMultiplier : public Multiplier {
public:
    Matrix multiply(const Matrix& a, const Matrix& b) const override {
        checkCompatible(a, b);
        Matrix c(a.rows(), b.cols());
        Eigen::Map<RowMajorMatrix> out(c.data(), static_cast<Eigen::Index>(c.rows()),
                                       static_cast<Eigen::Index>(c.cols()));
        out.noalias() = view(a) * view(b);
        return c;
    }
};

}

std::unique_ptr<Multiplier> makeMultiplier(const std::string& name) {
    if (name == "native") {
        return std::make_unique<NativeMultiplier>();
    }
    if (name == "eigen") {
        return std::make_unique<EigenMultiplier>();
    }
    throw std::invalid_argument("unknown backend: " + name);
}

}
