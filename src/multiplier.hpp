#pragma once

#include "matrix.hpp"

#include <memory>
#include <string>

namespace matmul {

class Multiplier {
public:
    virtual ~Multiplier() = default;
    virtual Matrix multiply(const Matrix& a, const Matrix& b) const = 0;
};

std::unique_ptr<Multiplier> makeMultiplier(const std::string& name);

}
