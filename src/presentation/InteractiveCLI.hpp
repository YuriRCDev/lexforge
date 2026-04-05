#pragma once

#include "application/DictConfigBuilder.hpp"

namespace presentation
{

/**
 * Guides the user through a step-by-step console prompt when lexforge is
 * launched without arguments. Each question maps to exactly one field on
 * DictConfigBuilder. Defaults are shown in brackets and accepted by pressing
 * Enter without input.
 *
 * Responsibilities:
 *   - Collect raw input from stdin and forward it to the builder.
 *   - Present menus for enumerated choices (charset, mode).
 *   - Prompt for new features: positional charsets, split options, filters.
 *
 * This type does not validate cross-field logic; that belongs to ConfigValidator.
 * It does not own the builder; it receives it by reference to stay decoupled
 * from the construction policy.
 */
class InteractiveCLI
{
public:
    void populate(application::DictConfigBuilder& builder) const;

private:
    void promptPositionalCharsets(application::DictConfigBuilder& builder) const;
    void promptSplitOptions(application::DictConfigBuilder& builder) const;
    void promptFilterOptions(application::DictConfigBuilder& builder) const;

    std::string prompt(const std::string& question, const std::string& defaultValue) const;
    bool        promptBool(const std::string& question, bool defaultValue) const;
    uint8_t     promptUint8(const std::string& question, uint8_t defaultValue) const;

    domain::CharsetType    promptCharset() const;
    domain::GenerationMode promptMode() const;
};

} // namespace presentation
