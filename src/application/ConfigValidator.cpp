#include "ConfigValidator.hpp"

#include <filesystem>

namespace application
{

void ConfigValidator::validate(const domain::DictConfig& config)
{
    validateLengthRange(config);
    validateCharset(config);
    validatePattern(config);
    validateNumericRange(config);
    validateSplit(config);
    validateOutput(config);
}

void ConfigValidator::validateLengthRange(const domain::DictConfig& config)
{
    if (config.minLength == 0)
        throw ValidationException("minLength must be at least 1.");

    if (config.minLength > config.maxLength)
        throw ValidationException("minLength cannot exceed maxLength.");

    if (config.maxLength > 32)
        throw ValidationException("maxLength cannot exceed 32.");
}

void ConfigValidator::validateCharset(const domain::DictConfig& config)
{
    if (config.charset == domain::CharsetType::Custom && config.customChars.empty())
        throw ValidationException("A custom charset was selected but no characters were provided.");

    if (config.charset == domain::CharsetType::Custom && config.customChars.size() < 2)
        throw ValidationException("Custom charset must contain at least two distinct characters.");
}

void ConfigValidator::validatePattern(const domain::DictConfig& config)
{
    if (config.mode != domain::GenerationMode::Pattern)
        return;

    if (config.pattern.empty())
        throw ValidationException("Pattern mode requires a non-empty mask string.");

    for (size_t i = 0; i < config.pattern.size(); ++i)
    {
        if (config.pattern[i] != '?')
            continue;

        if (i + 1 >= config.pattern.size())
            throw ValidationException("Incomplete placeholder token at end of pattern.");

        const char qualifier = config.pattern[i + 1];
        const std::string validQualifiers = "ludsab1234";

        if (validQualifiers.find(qualifier) == std::string::npos)
            throw ValidationException(std::string("Unknown pattern qualifier: ?") + qualifier);

        // Validate that referenced positional charsets are not empty.
        if (qualifier >= '1' && qualifier <= '4')
        {
            const size_t slot = static_cast<size_t>(qualifier - '1');

            if (config.positionalCharsets[slot].empty())
                throw ValidationException(
                    std::string("Pattern references ?") + qualifier
                    + " but --cs" + qualifier + " was not provided.");
        }

        ++i; // consume the qualifier character
    }
}

void ConfigValidator::validateNumericRange(const domain::DictConfig& config)
{
    if (!config.startValue && !config.endValue)
        return;

    if (config.charset != domain::CharsetType::Numeric)
        throw ValidationException("--start / --end are only supported with the numeric charset.");

    if (config.mode != domain::GenerationMode::Sequential)
        throw ValidationException("--start / --end are only supported in sequential mode.");

    if (config.startValue && config.endValue && *config.startValue > *config.endValue)
        throw ValidationException("--start value cannot be greater than --end value.");
}

void ConfigValidator::validateSplit(const domain::DictConfig& config)
{
    if (config.splitEntries == 0 && config.splitBytes == 0)
        return;

    if (config.splitEntries > 0 && config.splitBytes > 0)
        throw ValidationException("--split-entries and --split-mb are mutually exclusive.");

    if (config.outputPath.empty())
        throw ValidationException("Split mode requires an output file path (--output).");
}

void ConfigValidator::validateOutput(const domain::DictConfig& config)
{
    if (config.outputPath.empty())
        return;

    const auto parent = std::filesystem::path(config.outputPath).parent_path();

    if (!parent.empty() && !std::filesystem::exists(parent))
        throw ValidationException("Output directory does not exist: " + parent.string());
}

} // namespace application
