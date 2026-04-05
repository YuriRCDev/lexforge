#include "SequentialGenerator.hpp"
#include "infrastructure/CharsetResolver.hpp"
#include "infrastructure/ProgressTracker.hpp"

#include <cstdio>
#include <string>
#include <vector>

namespace infrastructure
{

void SequentialGenerator::generate(const domain::DictConfig& config, domain::IOutputWriter& writer)
{
    const std::string charset = CharsetResolver::resolve(config);

    // Numeric range mode: --start and/or --end were provided.
    if (config.startValue || config.endValue)
    {
        // Derive sensible bounds: start defaults to 0, end defaults to the
        // maximum value representable by maxLength digits in base 10.
        const uint64_t start = config.startValue.value_or(0ULL);
        const uint64_t end   = config.endValue.value_or(computeMaxForLength(10, config.maxLength));

        generateNumericRange(config, start, end, writer);
        return;
    }

    generateFullSpace(config, charset, writer);
}

void SequentialGenerator::generateFullSpace(const domain::DictConfig& config,
                                             const std::string& charset,
                                             domain::IOutputWriter& writer) const
{
    for (uint8_t length = config.minLength; length <= config.maxLength; ++length)
    {
        const size_t base = charset.size();
        std::vector<size_t> indices(length, 0);

        // Pre-allocate the output buffer at maximum width to avoid per-entry
        // allocation in the padding path. The buffer is reused across all entries
        // of the same length; only the content changes on each iteration.
        const size_t outputWidth = (config.paddingWidth > length)
                                       ? config.paddingWidth
                                       : static_cast<size_t>(length);

        std::string output(outputWidth, '0');
        const size_t padLen = outputWidth - static_cast<size_t>(length);

        // The content portion starts after the fixed padding prefix.
        char* const contentStart = &output[padLen];

        // Initialise the content portion to the first charset character.
        std::fill(contentStart, contentStart + length, charset[0]);

        while (true)
        {
            writer.writeLine(output);

            int pos = static_cast<int>(length) - 1;

            while (pos >= 0)
            {
                const size_t upos = static_cast<size_t>(pos);
                indices[upos]++;

                if (indices[upos] < base)
                {
                    contentStart[upos] = charset[indices[upos]];
                    break;
                }

                indices[upos]       = 0;
                contentStart[upos]  = charset[0];
                pos--;
            }

            if (pos < 0)
                break;
        }
    }
}

void SequentialGenerator::generateNumericRange(const domain::DictConfig& config,
                                                uint64_t start,
                                                uint64_t end,
                                                domain::IOutputWriter& writer) const
{
    const uint64_t total = end - start + 1;
    ProgressTracker progress(total);

    // Determine effective digit width: explicit paddingWidth takes priority,
    // otherwise we use the digit count of the end value so all entries align.
    const uint8_t width = config.paddingWidth > 0
                              ? config.paddingWidth
                              : static_cast<uint8_t>(std::to_string(end).size());

    char buf[32];

    for (uint64_t value = start; value <= end; ++value)
    {
        std::snprintf(buf, sizeof(buf), "%0*llu",
                      static_cast<int>(width),
                      static_cast<unsigned long long>(value));

        writer.writeLine(buf);
        progress.tick();
    }

    progress.finish();
}

uint64_t SequentialGenerator::computeMaxForLength(size_t base, uint8_t length) const
{
    uint64_t result = 1;

    for (uint8_t i = 0; i < length; ++i)
        result *= static_cast<uint64_t>(base);

    return result - 1;
}

} // namespace infrastructure
