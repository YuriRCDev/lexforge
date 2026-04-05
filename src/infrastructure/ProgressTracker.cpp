#include "ProgressTracker.hpp"

#include <cmath>
#include <cstdio>
#include <iomanip>
#include <sstream>

#ifdef _WIN32
    #include <io.h>
#else
    #include <unistd.h>
#endif

namespace infrastructure
{

namespace
{
    // Platform-specific file descriptor check, confined to this translation unit.
    bool stderrIsATTY()
    {
#ifdef _WIN32
        return _isatty(2) != 0;
#else
        return isatty(STDERR_FILENO) != 0;
#endif
    }
} // anonymous namespace

ProgressTracker::ProgressTracker(uint64_t totalEntries)
    : mTotal(totalEntries)
    , mStartTime(std::chrono::steady_clock::now())
{}

void ProgressTracker::tick()
{
    ++mCurrent;

    if (mCurrent % REDRAW_INTERVAL == 0 || mCurrent == mTotal)
        redraw();
}

void ProgressTracker::finish()
{
    if (!isTTY())
        return;

    mCurrent = mTotal;
    redraw();
    std::fprintf(stderr, "\n");
}

bool ProgressTracker::isTTY()
{
    return stderrIsATTY();
}

void ProgressTracker::redraw() const
{
    if (!isTTY())
        return;

    const auto   now     = std::chrono::steady_clock::now();
    const double elapsed = std::chrono::duration<double>(now - mStartTime).count();
    const double ratio   = mTotal > 0
                               ? static_cast<double>(mCurrent) / static_cast<double>(mTotal)
                               : 0.0;
    const int    filled  = static_cast<int>(std::round(ratio * BAR_WIDTH));
    const double eps     = elapsed > 0.0
                               ? static_cast<double>(mCurrent) / elapsed
                               : 0.0;
    const double eta     = (eps > 0.0 && mCurrent < mTotal)
                               ? static_cast<double>(mTotal - mCurrent) / eps
                               : 0.0;

    std::string bar(static_cast<size_t>(BAR_WIDTH), '-');
    for (int i = 0; i < filled; ++i)
        bar[static_cast<size_t>(i)] = '#';

    std::fprintf(stderr,
        "\r  [%s] %5.1f%%  %s  ETA %-8s  %s/s    ",
        bar.c_str(),
        ratio * 100.0,
        formatDuration(elapsed).c_str(),
        mCurrent < mTotal ? formatDuration(eta).c_str() : "done    ",
        formatThroughput(eps).c_str()
    );

    std::fflush(stderr);
}

std::string ProgressTracker::formatDuration(double seconds)
{
    const auto     s   = static_cast<uint64_t>(seconds);
    const uint64_t h   = s / 3600;
    const uint64_t m   = (s % 3600) / 60;
    const uint64_t sec = s % 60;

    char buf[24];

    if (h > 0)
        std::snprintf(buf, sizeof(buf), "%02llu:%02llu:%02llu",
                      static_cast<unsigned long long>(h),
                      static_cast<unsigned long long>(m),
                      static_cast<unsigned long long>(sec));
    else
        std::snprintf(buf, sizeof(buf), "%02llu:%02llu",
                      static_cast<unsigned long long>(m),
                      static_cast<unsigned long long>(sec));

    return buf;
}

std::string ProgressTracker::formatThroughput(double entriesPerSecond)
{
    char buf[16];

    if (entriesPerSecond >= 1'000'000.0)
        std::snprintf(buf, sizeof(buf), "%.1fM", entriesPerSecond / 1'000'000.0);
    else if (entriesPerSecond >= 1'000.0)
        std::snprintf(buf, sizeof(buf), "%.1fK", entriesPerSecond / 1'000.0);
    else
        std::snprintf(buf, sizeof(buf), "%.0f ", entriesPerSecond);

    return buf;
}

} // namespace infrastructure
