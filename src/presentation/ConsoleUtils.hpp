#pragma once

namespace presentation
{

/**
 * Provides portable console output helpers that degrade gracefully on Windows.
 *
 * Problem: the em-dash (U+2014) and box-drawing characters (U+2500) used in
 * headers and separators are multi-byte UTF-8 sequences. On Linux and macOS
 * terminals default to UTF-8 and render them correctly. On Windows the default
 * console code page is CP1252, which interprets the same bytes as separate
 * characters and produces mojibake such as "ÔÇö" and "ÔöÇ".
 *
 * Solution: detect the target OS at compile time and substitute ASCII-safe
 * equivalents on Windows without sacrificing readability on other platforms.
 * This avoids runtime locale detection, SetConsoleOutputCP calls, or any
 * platform API dependency.
 */
namespace ConsoleUtils
{

#ifdef _WIN32
    inline constexpr const char* DASH      = " - ";
    inline constexpr const char* SEPARATOR = "-------------------------------------------------------------";
#else
    inline constexpr const char* DASH      = " \xe2\x80\x94 ";   // UTF-8 em dash
    inline constexpr const char* SEPARATOR = "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80\xe2\x94\x80"
                                             "\xe2\x94\x80"; // 61 x U+2500
#endif

} // namespace ConsoleUtils

} // namespace presentation
