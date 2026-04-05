#include "OutputWriterFactory.hpp"
#include "FileWriter.hpp"
#include "StdoutWriter.hpp"
#include "OutputSplitter.hpp"

#include <memory>

namespace infrastructure
{

/**
 * Instantiation logic:
 *   1. Split mode (entries or bytes) — requires a non-empty output path, which
 *      ConfigValidator enforces. Returns an OutputSplitter wrapping FileWriters.
 *   2. File mode  — non-empty output path, no split. Returns a FileWriter.
 *   3. Stdout     — empty output path. Returns a StdoutWriter.
 *
 * Compression (--compress) is not yet wired here; it is listed in DictConfig
 * and preserved for a future GzipWriter implementation.
 */
std::unique_ptr<domain::IOutputWriter> OutputWriterFactory::create(const domain::DictConfig& config)
{
    if (config.splitEntries > 0)
        return std::make_unique<OutputSplitter>(config.outputPath, config.splitEntries);

    if (config.splitBytes > 0)
        return OutputSplitter::fromMaxBytes(config.outputPath, config.splitBytes);

    if (!config.outputPath.empty())
        return std::make_unique<FileWriter>(config.outputPath);

    return std::make_unique<StdoutWriter>();
}

} // namespace infrastructure
