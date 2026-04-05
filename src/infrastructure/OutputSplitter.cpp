#include "OutputSplitter.hpp"
#include "FileWriter.hpp"

#include <filesystem>
#include <iomanip>
#include <sstream>

namespace infrastructure
{

// ── Constructors ──────────────────────────────────────────────────────────────

OutputSplitter::OutputSplitter(const std::string& basePath,
                                uint64_t maxEntries,
                                uint64_t maxBytes)
    : mMaxEntries(maxEntries)
    , mMaxBytes(maxBytes)
{
    const std::filesystem::path p(basePath);
    mBaseExt  = p.extension().string();
    mBaseStem = (p.parent_path() / p.stem()).string();

    openNextShard();
}

OutputSplitter::OutputSplitter(const std::string& basePath, uint64_t maxEntries)
    : OutputSplitter(basePath, maxEntries, 0)
{}

std::unique_ptr<OutputSplitter> OutputSplitter::fromMaxBytes(const std::string& basePath,
                                                               uint64_t maxBytes)
{
    return std::unique_ptr<OutputSplitter>(new OutputSplitter(basePath, 0, maxBytes));
}

// ── IOutputWriter ─────────────────────────────────────────────────────────────

void OutputSplitter::writeLine(std::string_view line)
{
    const uint64_t entryBytes = static_cast<uint64_t>(line.size()) + 1;

    const bool entryLimitHit = mMaxEntries > 0 && mShardEntries >= mMaxEntries;
    const bool byteLimitHit  = mMaxBytes   > 0
                            && mShardBytes + entryBytes > mMaxBytes
                            && mShardEntries > 0; // never rotate before first entry

    if (entryLimitHit || byteLimitHit)
    {
        mCurrentShard->flush();
        mCurrentShard.reset();
        ++mShardIndex;
        mShardEntries = 0;
        mShardBytes   = 0;
        openNextShard();
    }

    mCurrentShard->writeLine(line);
    ++mShardEntries;
    mShardBytes += entryBytes;
}

void OutputSplitter::flush()
{
    if (mCurrentShard)
        mCurrentShard->flush();
}

// ── Private helpers ───────────────────────────────────────────────────────────

void OutputSplitter::openNextShard()
{
    mCurrentShard = std::make_unique<FileWriter>(shardPath());
}

std::string OutputSplitter::shardPath() const
{
    std::ostringstream oss;
    oss << mBaseStem
        << "_"
        << std::setw(3) << std::setfill('0') << (mShardIndex + 1)
        << mBaseExt;

    return oss.str();
}

} // namespace infrastructure
