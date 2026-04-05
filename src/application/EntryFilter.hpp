#pragma once

#include "domain/DictConfig.hpp"

#include <string_view>

namespace application
{

/**
 * Stateless predicate engine that decides whether a generated entry should be
 * written to the output or discarded.
 *
 * Architectural note:
 *   EntryFilter lives in the application layer because its predicates encode
 *   business rules about what constitutes a valid wordlist entry (e.g. "must
 *   contain a digit"). These rules reference DictConfig fields and have no
 *   dependency on any I/O mechanism, so they belong here rather than in
 *   infrastructure. GeneratorService wires EntryFilter into a FilteringWriter
 *   decorator without any strategy or writer needing to know about it.
 *
 * Filter rules (all optional, controlled by DictConfig fields):
 *   maxConsecutive  — rejects entries where any character repeats more than N
 *                     times in an unbroken run. O(n), no allocations.
 *   requireDigit    — rejects entries that contain no ASCII digit (0-9).
 *   requireUpper    — rejects entries that contain no ASCII uppercase letter.
 *   requireLower    — rejects entries that contain no ASCII lowercase letter.
 *   requireSpecial  — rejects entries that contain no printable non-alphanumeric
 *                     ASCII character.
 *
 * All methods are static because the filter carries no mutable state.
 */
class EntryFilter
{
public:
    /**
     * Returns true if the entry satisfies all active filter rules in the config.
     * Returns false if any rule rejects it. An empty entry always passes to
     * avoid special-casing in generator strategies.
     */
    static bool accepts(std::string_view entry, const domain::DictConfig& config);

private:
    static bool checkMaxConsecutive(std::string_view entry, uint8_t maxRun);
    static bool checkRequireDigit(std::string_view entry);
    static bool checkRequireUpper(std::string_view entry);
    static bool checkRequireLower(std::string_view entry);
    static bool checkRequireSpecial(std::string_view entry);
};

} // namespace application
