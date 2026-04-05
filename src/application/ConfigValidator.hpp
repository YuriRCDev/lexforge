#pragma once

#include "domain/DictConfig.hpp"

#include <stdexcept>
#include <string>

namespace application
{

/**
 * Performs semantic validation on a fully assembled DictConfig.
 *
 * This is the single authoritative location for all cross-field business rules.
 * Neither the builder nor the presentation layer duplicates these checks. Each
 * private method validates one concern group and throws ValidationException with
 * a human-readable message on the first rule violated, stopping validation
 * early to give the clearest possible error.
 *
 * Validation groups:
 *   - Length range:      minLength, maxLength bounds and ordering.
 *   - Charset:           custom charset completeness.
 *   - Pattern:           token syntax, known qualifiers, non-empty positional slots.
 *   - Numeric range:     start/end ordering and charset/mode compatibility.
 *   - Split:             mutual exclusion of split modes, output path requirement.
 *   - Output:            parent directory existence check.
 */
class ConfigValidator
{
public:

    class ValidationException : public std::runtime_error
    {
    public:
        explicit ValidationException(const std::string& message)
            : std::runtime_error(message)
        {}
    };

    static void validate(const domain::DictConfig& config);

private:
    static void validateLengthRange(const domain::DictConfig& config);
    static void validateCharset(const domain::DictConfig& config);
    static void validatePattern(const domain::DictConfig& config);
    static void validateNumericRange(const domain::DictConfig& config);
    static void validateSplit(const domain::DictConfig& config);
    static void validateOutput(const domain::DictConfig& config);
};

} // namespace application
