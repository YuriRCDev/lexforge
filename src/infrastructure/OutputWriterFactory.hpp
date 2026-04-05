#pragma once

#include "domain/DictConfig.hpp"
#include "domain/IOutputWriter.hpp"

#include <memory>

namespace infrastructure
{

/**
 * Factory that selects the correct IOutputWriter implementation from the output
 * fields of a DictConfig. This is the single point where the output routing
 * decision is made, keeping main.cpp and GeneratorService free of concrete
 * writer types.
 *
 * Selection policy (evaluated in order):
 *   splitEntries > 0   -> OutputSplitter (entry-based rotation)
 *   splitBytes   > 0   -> OutputSplitter (size-based rotation)
 *   outputPath non-empty -> FileWriter
 *   otherwise          -> StdoutWriter
 */
class OutputWriterFactory
{
public:
    static std::unique_ptr<domain::IOutputWriter> create(const domain::DictConfig& config);
};

} // namespace infrastructure
