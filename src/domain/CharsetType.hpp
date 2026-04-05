#pragma once

namespace domain
{

/**
 * Enumerates the character set types available for wordlist generation. Each
 * value maps to a concrete set of characters that the generator will iterate
 * over when building entries. Custom extends this with a user-supplied string.
 */
enum class CharsetType
{
    Numeric,        // 0–9
    Alpha,          // a–z  A–Z
    AlphaLower,     // a–z
    AlphaUpper,     // A–Z
    Alphanumeric,   // 0–9  a–z  A–Z
    Special,        // printable non-alphanumeric ASCII
    Full,           // all printable ASCII (0x20–0x7E)
    Custom          // user-defined character string
};

} // namespace domain
