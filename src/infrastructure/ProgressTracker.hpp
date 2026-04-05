#pragma once

#include <chrono>
#include <cstdint>
#include <string>

namespace infrastructure
{

/**
 * Renders a live progress bar to stderr during long-running generation jobs.
 *
 * Design decisions:
 *   - Written to stderr so that piping stdout to a cracking tool does not
 *     interleave bar escape sequences with wordlist entries.
 *   - Silenced automatically when stderr is not a TTY (e.g. when redirected
 *     to a log file), avoiding ANSI escape sequence pollution in non-interactive
 *     environments. Detection is done via isatty()/​_isatty() at runtime.
 *   - Redrawn only every REDRAW_INTERVAL entries to keep the overhead of tick()
 *     negligible relative to the I/O cost of writing entries. At 50,000 entries
 *     per redraw and typical generation speeds the bar updates several times
 *     per second without measurable throughput impact.
 *   - Helper methods (formatDuration, formatThroughput) are static because they
 *     carry no instance state. isTTY() is also static so callers can query it
 *     before constructing a tracker.
 *
 * Usage:
 *   ProgressTracker progress(totalEntries);
 *   for (auto& entry : entries) { write(entry); progress.tick(); }
 *   progress.finish();
 */
class ProgressTracker
{
public:
    explicit ProgressTracker(uint64_t totalEntries);

    /**
     * Records one entry written. Redraws the bar every REDRAW_INTERVAL
     * entries and on the final entry. No-op when stderr is not a TTY.
     */
    void tick();

    /**
     * Forces a final redraw at 100% and emits a newline so subsequent console
     * output starts on a clean line. No-op when stderr is not a TTY.
     */
    void finish();

    /**
     * Returns true when stderr is connected to an interactive terminal.
     * Used by tick() and finish() to decide whether to render anything.
     */
    static bool isTTY();

private:
    void redraw() const;

    static std::string formatDuration(double seconds);
    static std::string formatThroughput(double entriesPerSecond);

    uint64_t mTotal;
    uint64_t mCurrent = 0;
    std::chrono::steady_clock::time_point mStartTime;

    static constexpr uint64_t REDRAW_INTERVAL = 50'000;
    static constexpr int      BAR_WIDTH       = 40;
};

} // namespace infrastructure
