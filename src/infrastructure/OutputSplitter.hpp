#pragma once

#include "domain/IOutputWriter.hpp"

#include <cstdint>
#include <memory>
#include <string>

namespace infrastructure
{

/**
 * IOutputWriter decorator that transparently partitions output across multiple
 * shard files. It wraps FileWriter instances and rotates to a new shard
 * whenever the current one reaches its configured limit.
 *
 * Two split policies (exactly one must be active, enforced by ConfigValidator):
 *   Entry-based — rotate after exactly N entries regardless of entry size.
 *   Size-based  — rotate when the current shard would exceed N bytes after
 *                 writing the next entry. The current entry is always completed
 *                 before rotation, so no entry is ever split across two files.
 *
 * Shard naming:
 *   Given --output dict.txt, shards are named dict_001.txt, dict_002.txt, ...
 *   The stem and extension are split at the last dot. If there is no extension
 *   the index is appended directly: dict -> dict_001, dict_002, dict_003.
 *   Indices are zero-padded to three digits (up to 999 shards).
 *
 * The caller must invoke flush() after the last writeLine(). OutputSplitter
 * delegates flush() to the currently open shard.
 *
 * Construction:
 *   Use the constructor for entry-based splitting.
 *   Use OutputSplitter::fromMaxBytes() for size-based splitting.
 *   Both return a heap-allocated instance via unique_ptr for consistency with
 *   the rest of the factory pattern used in the project.
 */
class OutputSplitter : public domain::IOutputWriter
{
public:
    /**
     * Entry-based constructor. Rotates after every maxEntries writes.
     */
    explicit OutputSplitter(const std::string& basePath, uint64_t maxEntries);

    /**
     * Size-based factory. Rotates when adding the next entry would push the
     * current shard past maxBytes. Returns a heap-allocated instance so that
     * the call site stores it as unique_ptr<IOutputWriter>, consistent with
     * FileWriter and StdoutWriter construction via OutputWriterFactory.
     */
    static std::unique_ptr<OutputSplitter> fromMaxBytes(const std::string& basePath,
                                                         uint64_t maxBytes);

    void writeLine(std::string_view line) override;
    void flush() override;

private:
    OutputSplitter(const std::string& basePath, uint64_t maxEntries, uint64_t maxBytes);

    void        openNextShard();
    std::string shardPath() const;

    std::string  mBaseStem;
    std::string  mBaseExt;
    uint64_t     mMaxEntries;
    uint64_t     mMaxBytes;
    uint64_t     mShardIndex   = 0;
    uint64_t     mShardEntries = 0;
    uint64_t     mShardBytes   = 0;

    std::unique_ptr<domain::IOutputWriter> mCurrentShard;
};

} // namespace infrastructure
