#pragma once

#include "domain/DictConfig.hpp"
#include "domain/IGeneratorStrategy.hpp"
#include "domain/IOutputWriter.hpp"

#include <memory>

namespace application
{

/**
 * Facade that orchestrates a single generation job.
 *
 * Responsibilities:
 *   1. Validate the config via ConfigValidator before doing any work.
 *   2. Short-circuit to DryRunEstimator when dryRun == true.
 *   3. Wrap the writer in a FilteringWriter so that every entry passes through
 *      EntryFilter before reaching the real output sink. This keeps filter logic
 *      out of all generator strategy implementations.
 *   4. Delegate actual generation to the injected IGeneratorStrategy.
 *   5. Flush the writer after generation completes.
 *
 * The service holds no knowledge of how entries are produced or where they are
 * written; both are injected through interfaces. This makes the service trivially
 * testable and open to new strategies and writers without modification.
 */
class GeneratorService
{
public:
    GeneratorService(std::unique_ptr<domain::IGeneratorStrategy> strategy,
                     std::unique_ptr<domain::IOutputWriter> writer);

    void run(const domain::DictConfig& config);

private:
    std::unique_ptr<domain::IGeneratorStrategy> mStrategy;
    std::unique_ptr<domain::IOutputWriter>      mWriter;
};

} // namespace application
