#pragma once

#include "matrix.hpp"

#include <memory>
#include <string>

namespace matmul {

/** @brief Interface for a multiplication backend (Strategy pattern). */
class Multiplier {
public:
    virtual ~Multiplier() = default;

    /** @brief Returns a * b. @throws std::invalid_argument if the sizes do not match. */
    virtual Matrix multiply(const Matrix& a, const Matrix& b) const = 0;
};

/** @brief Creates the backend named "native" or "eigen".
 *  @throws std::invalid_argument for any other name. */
std::unique_ptr<Multiplier> makeMultiplier(const std::string& name);

}
