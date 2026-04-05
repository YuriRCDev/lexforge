#pragma once

#include "domain/DictConfig.hpp"

#include <cstdint>

namespace application
{

/**
 * Computes the estimated entry count and disk size for a given DictConfig
 * without running any generator. Used by GeneratorService when dryRun == true.
 *
 * Architectural note:
 *   This class lives in the application layer and deliberately does not call
 *   CharsetResolver (infrastructure). Charset sizes are computed directly from
 *   DictConfig fields via resolveCharsetSize(), which must stay in sync with
 *   CharsetResolver's actual string lengths. This keeps the application layer
 *   free of infrastructure dependencies while preserving exact estimates for
 *   all predefined charsets.
 *
 * Estimation accuracy:
 *   - Exact for numeric range mode (end - start + 1).
 *   - Exact for full-space mode when no filters are active (sum of base^len).
 *   - Approximate when filters are active; the print() output notes this.
 *   - Pattern mode is not yet estimated (entry count depends on token expansion).
 */
class DryRunEstimator
{
public:

    struct Estimate
    {
        uint64_t entryCount  = 0;
        uint64_t bytesOnDisk = 0; // Each entry contributes len(entry) + 1 bytes (newline).
    };

    static Estimate compute(const domain::DictConfig& config);
    static void     print(const Estimate& estimate, const domain::DictConfig& config);

private:
    /**
     * Returns the number of distinct characters in the resolved charset for the
     * given config without calling CharsetResolver. Must match the string lengths
     * produced by CharsetResolver::resolve() for each CharsetType value.
     */
    static uint64_t resolveCharsetSize(const domain::DictConfig& config);
    static uint64_t pow64(uint64_t base, uint8_t exp);
};

} // namespace application
