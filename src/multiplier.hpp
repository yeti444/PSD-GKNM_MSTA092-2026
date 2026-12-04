#pragma once

#include "matrix.hpp"

#include <memory>
#include <string>

namespace matmul {

/** @brief Interface for a multiplication backend (Strategy pattern). */
class Multiplier {
public:
    /** @brief Virtual, so a backend can be destroyed through this interface. */
    virtual ~Multiplier() = default;

    /** @brief Multiplies two matrices.
     *  @param a Left operand.
     *  @param b Right operand.
     *  @return The product a * b.
     *  @throws std::invalid_argument if the sizes do not match. */
    virtual Matrix multiply(const Matrix& a, const Matrix& b) const = 0;
};

/** @brief Creates the backend named "native" or "eigen".
 *  @param name Name of the backend.
 *  @return The new backend.
 *  @throws std::invalid_argument for any other name. */
std::unique_ptr<Multiplier> makeMultiplier(const std::string& name);

}
