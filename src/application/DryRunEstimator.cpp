#include "DryRunEstimator.hpp"

#include <iostream>
#include <string>

namespace application
{

DryRunEstimator::Estimate DryRunEstimator::compute(const domain::DictConfig& config)
{
    Estimate est;

    if (config.startValue || config.endValue)
    {
        const uint64_t start = config.startValue.value_or(0ULL);
        const uint64_t end   = config.endValue.value_or(pow64(10, config.maxLength) - 1);

        est.entryCount = end - start + 1;

        const uint8_t width = config.paddingWidth > 0
                                  ? config.paddingWidth
                                  : static_cast<uint8_t>(std::to_string(end).size());

        est.bytesOnDisk = est.entryCount * (static_cast<uint64_t>(width) + 1);
        return est;
    }

    const uint64_t base = resolveCharsetSize(config);

    for (uint8_t len = config.minLength; len <= config.maxLength; ++len)
    {
        const uint64_t count = pow64(base, len);
        est.entryCount  += count;

        const uint8_t effectiveWidth = config.paddingWidth > len ? config.paddingWidth : len;
        est.bytesOnDisk += count * (static_cast<uint64_t>(effectiveWidth) + 1);
    }

    return est;
}

void DryRunEstimator::print(const Estimate& est, const domain::DictConfig& config)
{
    auto formatBytes = [](uint64_t bytes) -> std::string
    {
        constexpr uint64_t KB = 1024;
        constexpr uint64_t MB = 1024 * KB;
        constexpr uint64_t GB = 1024 * MB;

        char buf[32];
        if (bytes >= GB)
            std::snprintf(buf, sizeof(buf), "%.2f GB", static_cast<double>(bytes) / GB);
        else if (bytes >= MB)
            std::snprintf(buf, sizeof(buf), "%.2f MB", static_cast<double>(bytes) / MB);
        else if (bytes >= KB)
            std::snprintf(buf, sizeof(buf), "%.2f KB", static_cast<double>(bytes) / KB);
        else
            std::snprintf(buf, sizeof(buf), "%llu B", static_cast<unsigned long long>(bytes));

        return buf;
    };

    std::cout
        << "\n  [dry-run] Estimated output\n"
        << "  ------------------------------------\n"
        << "  Entries   : " << est.entryCount << "\n"
        << "  Disk size : " << formatBytes(est.bytesOnDisk) << "\n"
        << "  Output    : " << (config.outputPath.empty() ? "stdout" : config.outputPath) << "\n";

    if (config.splitEntries > 0)
        std::cout << "  Shards    : ~"
                  << (est.entryCount + config.splitEntries - 1) / config.splitEntries
                  << " files of " << config.splitEntries << " entries each\n";

    if (config.splitBytes > 0)
        std::cout << "  Shards    : ~"
                  << (est.bytesOnDisk + config.splitBytes - 1) / config.splitBytes
                  << " files of " << formatBytes(config.splitBytes) << " each\n";

    if (config.maxConsecutive > 0 || config.requireDigit || config.requireUpper
        || config.requireLower || config.requireSpecial)
    {
        std::cout << "  Filters   : active (actual entry count will be lower)\n";
    }

    std::cout << "\n";
}

uint64_t DryRunEstimator::resolveCharsetSize(const domain::DictConfig& config)
{
    // Charset sizes are computed directly from DictConfig to avoid pulling
    // CharsetResolver (infrastructure) into the application layer. The counts
    // below must stay in sync with CharsetResolver's actual string lengths.
    switch (config.charset)
    {
        case domain::CharsetType::Numeric:      return 10;
        case domain::CharsetType::AlphaLower:   return 26;
        case domain::CharsetType::AlphaUpper:   return 26;
        case domain::CharsetType::Alpha:        return 52;
        case domain::CharsetType::Alphanumeric: return 62;
        case domain::CharsetType::Special:      return 32;
        case domain::CharsetType::Full:         return 94;
        case domain::CharsetType::Custom:       return config.customChars.size();
    }

    return 10;
}

uint64_t DryRunEstimator::pow64(uint64_t base, uint8_t exp)
{
    uint64_t result = 1;

    for (uint8_t i = 0; i < exp; ++i)
        result *= base;

    return result;
}

} // namespace application
