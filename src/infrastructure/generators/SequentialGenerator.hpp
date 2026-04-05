#pragma once

#include "domain/IGeneratorStrategy.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace infrastructure
{

/**
 * Iterates all strings of length [minLength, maxLength] over the resolved
 * charset in lexicographic order. This is the primary strategy for numeric and
 * alphanumeric wordlists and is equivalent to the default crunch behaviour.
 *
 * Two execution paths:
 *
 *   Full-space mode  — used when no startValue / endValue are set.
 *     Iterates every combination using a mixed-radix counter. The output buffer
 *     is pre-allocated at max(paddingWidth, length) and reused across all entries
 *     of the same length, avoiding per-entry heap allocation in the hot loop.
 *
 *   Numeric range mode — used when startValue and/or endValue are set.
 *     Iterates from start to end using a plain uint64_t counter and snprintf with
 *     a fixed-width format string. A ProgressTracker renders a live bar to stderr
 *     when stderr is a TTY. Only valid when charset == Numeric.
 */
class SequentialGenerator : public domain::IGeneratorStrategy
{
public:
    void generate(const domain::DictConfig& config, domain::IOutputWriter& writer) override;

private:
    void generateFullSpace(const domain::DictConfig& config,
                           const std::string& charset,
                           domain::IOutputWriter& writer) const;

    void generateNumericRange(const domain::DictConfig& config,
                              uint64_t start,
                              uint64_t end,
                              domain::IOutputWriter& writer) const;

    uint64_t computeMaxForLength(size_t base, uint8_t length) const;
};

} // namespace infrastructure
