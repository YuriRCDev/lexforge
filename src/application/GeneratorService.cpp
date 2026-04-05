#include "GeneratorService.hpp"
#include "ConfigValidator.hpp"
#include "DryRunEstimator.hpp"
#include "EntryFilter.hpp"

#include "domain/IOutputWriter.hpp"

#include <string_view>

namespace application
{

// ── FilteringWriter ───────────────────────────────────────────────────────────

/**
 * Local decorator that intercepts every writeLine call, runs the entry through
 * EntryFilter, and forwards it to the real writer only if it passes. Defined in
 * this translation unit because it is an implementation detail of GeneratorService
 * and has no reason to be visible elsewhere.
 */
class FilteringWriter : public domain::IOutputWriter
{
public:
    FilteringWriter(domain::IOutputWriter& inner, const domain::DictConfig& config)
        : mInner(inner)
        , mConfig(config)
    {}

    void writeLine(std::string_view line) override
    {
        if (EntryFilter::accepts(line, mConfig))
            mInner.writeLine(line);
    }

    void flush() override
    {
        mInner.flush();
    }

private:
    domain::IOutputWriter&    mInner;
    const domain::DictConfig& mConfig;
};

// ── GeneratorService ──────────────────────────────────────────────────────────

GeneratorService::GeneratorService(std::unique_ptr<domain::IGeneratorStrategy> strategy,
                                   std::unique_ptr<domain::IOutputWriter> writer)
    : mStrategy(std::move(strategy))
    , mWriter(std::move(writer))
{}

void GeneratorService::run(const domain::DictConfig& config)
{
    ConfigValidator::validate(config);

    if (config.dryRun)
    {
        const DryRunEstimator::Estimate est = DryRunEstimator::compute(config);
        DryRunEstimator::print(est, config);
        return;
    }

    // Wrap the real writer in a filter only when at least one filter is active.
    // This avoids the overhead of a virtual dispatch per entry on unfiltered jobs.
    const bool filtersActive = config.maxConsecutive > 0
                            || config.requireDigit
                            || config.requireUpper
                            || config.requireLower
                            || config.requireSpecial;

    if (filtersActive)
    {
        FilteringWriter filtered(*mWriter, config);
        mStrategy->generate(config, filtered);
        filtered.flush();
    }
    else
    {
        mStrategy->generate(config, *mWriter);
        mWriter->flush();
    }
}

} // namespace application
