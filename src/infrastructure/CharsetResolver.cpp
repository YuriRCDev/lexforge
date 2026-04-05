#include "CharsetResolver.hpp"

namespace infrastructure
{

std::string CharsetResolver::resolve(const domain::DictConfig& config)
{
    switch (config.charset)
    {
        case domain::CharsetType::Numeric:
            return NUMERIC;

        case domain::CharsetType::AlphaLower:
            return ALPHA_LOWER;

        case domain::CharsetType::AlphaUpper:
            return ALPHA_UPPER;

        case domain::CharsetType::Alpha:
            return std::string(ALPHA_LOWER) + ALPHA_UPPER;

        case domain::CharsetType::Alphanumeric:
            return std::string(NUMERIC) + ALPHA_LOWER + ALPHA_UPPER;

        case domain::CharsetType::Special:
            return SPECIAL;

        case domain::CharsetType::Full:
            return std::string(NUMERIC) + ALPHA_LOWER + ALPHA_UPPER + SPECIAL;

        case domain::CharsetType::Custom:
            return config.customChars;
    }

    // Unreachable: all CharsetType values are handled above. The compiler
    // warning suppression below is intentional; a default case would hide
    // unhandled enumerators added in the future.
    __builtin_unreachable();
}

} // namespace infrastructure
