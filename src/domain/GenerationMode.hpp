#pragma once

namespace domain
{

/**
 * Controls the traversal strategy used by the generator engine. Sequential
 * iterates entries in lexicographic order; Permutation produces all orderings
 * of the charset without repetition; Pattern applies a user-defined mask where
 * each placeholder character is substituted with a member of the charset.
 */
enum class GenerationMode
{
    Sequential,     // ordered iteration from min to max length
    Permutation,    // all permutations of the resolved charset
    Pattern         // mask-based substitution (e.g. "??d-??l")
};

} // namespace domain
