#pragma once

#include "CharsetType.hpp"
#include "GenerationMode.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>

namespace domain
{

/**
 * Plain data structure that fully describes a wordlist generation job.
 *
 * Design notes:
 *   - All fields carry sensible defaults so that a minimally configured builder
 *     already produces a valid sequential numeric job.
 *   - Validation logic lives exclusively in ConfigValidator; this type is free
 *     of behaviour by design to keep it trivially copyable and testable.
 *   - Fields are grouped by concern and documented individually so that readers
 *     of any single field understand its interaction with the rest of the config
 *     without having to read the whole validator.
 */
struct DictConfig
{
    // ── Entry length ──────────────────────────────────────────────────────────

    uint8_t minLength = 1;
    uint8_t maxLength = 8;

    // ── Character set ─────────────────────────────────────────────────────────

    CharsetType charset = CharsetType::Numeric;

    /**
     * Active when charset == CharsetType::Custom. Must contain at least two
     * distinct characters; the builder sets this automatically when customChars()
     * is called, which also flips charset to Custom.
     */
    std::string customChars;

    /**
     * Up to four named per-position charsets for use inside pattern masks as
     * ?1 through ?4. Index 0 maps to ?1, index 1 to ?2, and so on. Slots that
     * are left empty are silently ignored during token resolution; the pattern
     * validator will catch references to empty slots before generation begins.
     */
    std::array<std::string, 4> positionalCharsets;

    // ── Generation strategy ───────────────────────────────────────────────────

    GenerationMode mode = GenerationMode::Sequential;

    /**
     * Active when mode == GenerationMode::Pattern. Supports the hashcat mask
     * syntax: ?l (a-z), ?u (A-Z), ?d (0-9), ?s (special), ?a (all printable),
     * and ?1 through ?4 for user-defined per-position charsets. Any character
     * that is not part of a two-character ?X token is emitted verbatim.
     */
    std::string pattern;

    // ── Numeric range ─────────────────────────────────────────────────────────

    /**
     * Inclusive lower bound for sequential numeric generation. When absent the
     * generator starts at zero. Only honoured when charset == Numeric and
     * mode == Sequential; the validator rejects it otherwise.
     */
    std::optional<uint64_t> startValue;

    /**
     * Inclusive upper bound for sequential numeric generation. When absent the
     * generator runs to the maximum value representable by maxLength digits.
     * Subject to the same constraint as startValue.
     */
    std::optional<uint64_t> endValue;

    // ── Output ────────────────────────────────────────────────────────────────

    /**
     * Destination file path. An empty string routes output to stdout, which
     * allows piping directly into password-cracking tools without a temporary
     * file. Split mode requires a non-empty path because it derives shard names
     * from the base filename.
     */
    std::string outputPath;

    bool compressOutput = false;

    /**
     * When greater than zero the output is split into multiple files each
     * containing at most splitEntries entries. Files are named by appending a
     * zero-padded shard index to the base name, e.g. dict_001.txt, dict_002.txt.
     * Mutually exclusive with splitBytes; the validator enforces this.
     */
    uint64_t splitEntries = 0;

    /**
     * When greater than zero the output is split into files each no larger than
     * splitBytes bytes (approximate; the current entry is always completed before
     * rotating). Mutually exclusive with splitEntries.
     */
    uint64_t splitBytes = 0;

    // ── Formatting ────────────────────────────────────────────────────────────

    /**
     * Minimum digit width for numeric entries. When greater than zero, entries
     * shorter than this width are left-padded with zeroes, e.g. paddingWidth = 8
     * turns 42 into 00000042. Has no effect on non-numeric charsets.
     */
    uint8_t paddingWidth = 0;

    // ── Output filters ────────────────────────────────────────────────────────

    /**
     * Maximum number of the same character that may appear consecutively in an
     * entry. Zero means unlimited. For example maxConsecutive = 2 rejects "aaa"
     * but accepts "aa" and "aba". Applied after generation, before writing.
     */
    uint8_t maxConsecutive = 0;

    /**
     * When true, entries that contain no digit character (0-9) are discarded.
     * Useful for reducing the size of alpha or full-charset wordlists to entries
     * that are more likely to be real passwords.
     */
    bool requireDigit = false;

    /**
     * When true, entries that contain no uppercase letter are discarded.
     */
    bool requireUpper = false;

    /**
     * When true, entries that contain no lowercase letter are discarded.
     */
    bool requireLower = false;

    /**
     * When true, entries that contain no special (non-alphanumeric) character
     * are discarded.
     */
    bool requireSpecial = false;

    // ── Behaviour ─────────────────────────────────────────────────────────────

    /**
     * When true the generator computes and prints the estimated entry count and
     * output size without writing any data. Filters are not applied during
     * estimation because their effect on entry count is not known in advance.
     */
    bool dryRun = false;
};

} // namespace domain
