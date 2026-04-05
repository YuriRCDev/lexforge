#pragma once

#include "domain/DictConfig.hpp"

#include <stdexcept>
#include <string>
#include <string_view>

namespace application
{

/**
 * Fluent builder for DictConfig.
 *
 * Both ArgParser and InteractiveCLI use this type to assemble a config from
 * their respective input sources without coupling those sources to each other
 * or to DictConfig directly. The builder provides a single validated path into
 * config construction.
 *
 * build() performs a quick structural check (e.g. minLength <= maxLength) and
 * throws ConfigException if something is obviously wrong. Deep semantic and
 * cross-field validation is delegated to ConfigValidator inside GeneratorService
 * so that all rules live in one place and are applied regardless of how the
 * config was assembled.
 */
class DictConfigBuilder
{
public:

    class ConfigException : public std::runtime_error
    {
    public:
        explicit ConfigException(const std::string& message)
            : std::runtime_error(message)
        {}
    };

    // ── Length ────────────────────────────────────────────────────────────────

    DictConfigBuilder& minLength(uint8_t value)
    {
        mConfig.minLength = value;
        return *this;
    }

    DictConfigBuilder& maxLength(uint8_t value)
    {
        mConfig.maxLength = value;
        return *this;
    }

    // ── Charset ───────────────────────────────────────────────────────────────

    DictConfigBuilder& charset(domain::CharsetType type)
    {
        mConfig.charset = type;
        return *this;
    }

    DictConfigBuilder& customChars(std::string_view chars)
    {
        mConfig.charset     = domain::CharsetType::Custom;
        mConfig.customChars = std::string(chars);
        return *this;
    }

    /**
     * Sets one of the four per-position charsets used by pattern tokens ?1-?4.
     * Index is zero-based (0 = ?1, 1 = ?2, ...). Out-of-range indices are
     * silently ignored to keep the builder robust against CLI parsing errors;
     * ConfigValidator will catch any pattern references to empty slots.
     */
    DictConfigBuilder& positionalCharset(size_t index, std::string_view chars)
    {
        if (index < mConfig.positionalCharsets.size())
            mConfig.positionalCharsets[index] = std::string(chars);

        return *this;
    }

    // ── Generation mode ───────────────────────────────────────────────────────

    DictConfigBuilder& mode(domain::GenerationMode generationMode)
    {
        mConfig.mode = generationMode;
        return *this;
    }

    DictConfigBuilder& pattern(std::string_view mask)
    {
        mConfig.mode    = domain::GenerationMode::Pattern;
        mConfig.pattern = std::string(mask);
        return *this;
    }

    // ── Numeric range ─────────────────────────────────────────────────────────

    DictConfigBuilder& startValue(uint64_t value)
    {
        mConfig.startValue = value;
        return *this;
    }

    DictConfigBuilder& endValue(uint64_t value)
    {
        mConfig.endValue = value;
        return *this;
    }

    // ── Output ────────────────────────────────────────────────────────────────

    DictConfigBuilder& outputPath(std::string_view path)
    {
        mConfig.outputPath = std::string(path);
        return *this;
    }

    DictConfigBuilder& compressOutput(bool enabled)
    {
        mConfig.compressOutput = enabled;
        return *this;
    }

    DictConfigBuilder& splitEntries(uint64_t count)
    {
        mConfig.splitEntries = count;
        return *this;
    }

    DictConfigBuilder& splitBytes(uint64_t bytes)
    {
        mConfig.splitBytes = bytes;
        return *this;
    }

    // ── Formatting ────────────────────────────────────────────────────────────

    DictConfigBuilder& paddingWidth(uint8_t width)
    {
        mConfig.paddingWidth = width;
        return *this;
    }

    // ── Filters ───────────────────────────────────────────────────────────────

    DictConfigBuilder& maxConsecutive(uint8_t value)
    {
        mConfig.maxConsecutive = value;
        return *this;
    }

    DictConfigBuilder& requireDigit(bool enabled)
    {
        mConfig.requireDigit = enabled;
        return *this;
    }

    DictConfigBuilder& requireUpper(bool enabled)
    {
        mConfig.requireUpper = enabled;
        return *this;
    }

    DictConfigBuilder& requireLower(bool enabled)
    {
        mConfig.requireLower = enabled;
        return *this;
    }

    DictConfigBuilder& requireSpecial(bool enabled)
    {
        mConfig.requireSpecial = enabled;
        return *this;
    }

    // ── Behaviour ─────────────────────────────────────────────────────────────

    DictConfigBuilder& dryRun(bool enabled)
    {
        mConfig.dryRun = enabled;
        return *this;
    }

    // ── Build ─────────────────────────────────────────────────────────────────

    /**
     * Performs a quick structural check and returns the assembled config.
     * Throws ConfigException on obvious structural errors. Deep semantic
     * validation happens later inside ConfigValidator::validate().
     */
    domain::DictConfig build()
    {
        if (mConfig.minLength > mConfig.maxLength)
            throw ConfigException("minLength cannot be greater than maxLength.");

        if (mConfig.charset == domain::CharsetType::Custom && mConfig.customChars.empty())
            throw ConfigException("Custom charset requires a non-empty character string.");

        if (mConfig.mode == domain::GenerationMode::Pattern && mConfig.pattern.empty())
            throw ConfigException("Pattern mode requires a non-empty mask string.");

        if (mConfig.splitEntries > 0 && mConfig.splitBytes > 0)
            throw ConfigException("--split-entries and --split-mb are mutually exclusive.");

        return mConfig;
    }

private:
    domain::DictConfig mConfig;
};

} // namespace application
