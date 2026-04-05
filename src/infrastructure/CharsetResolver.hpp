#pragma once

#include "domain/DictConfig.hpp"

#include <string>

namespace infrastructure
{

/**
 * Resolves a DictConfig charset field into the concrete character string that
 * generator strategies iterate over. This is the single place where the mapping
 * from CharsetType to actual characters is defined, keeping generator
 * implementations free of that knowledge.
 */
class CharsetResolver
{
public:
    static std::string resolve(const domain::DictConfig& config);

    // Predefined character sets, exposed for reuse by the pattern engine.
    static constexpr const char* NUMERIC       = "0123456789";
    static constexpr const char* ALPHA_LOWER   = "abcdefghijklmnopqrstuvwxyz";
    static constexpr const char* ALPHA_UPPER   = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static constexpr const char* SPECIAL       = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";
};

} // namespace infrastructure
