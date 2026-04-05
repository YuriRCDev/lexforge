#pragma once

#include "application/DictConfigBuilder.hpp"

namespace presentation
{

/**
 * Parses argc/argv and populates a DictConfigBuilder.
 *
 * Follows GNU flag conventions: short flags use a single dash (-m), long flags
 * use double dash (--min). Flags that take a value consume the next argv token.
 * Unknown flags throw ParseException; missing arguments for a flag do the same.
 *
 * This parser does not validate cross-field logic. Its sole responsibility is
 * mapping string tokens to builder calls. ConfigValidator owns validation.
 *
 * Supported flags (see printUsage() for the authoritative list):
 *   -m / --min, -M / --max           Entry length bounds
 *   -t / --charset, -c / --chars     Charset selection and custom chars
 *   --cs1 .. --cs4                   Per-position charsets for ?1-?4 patterns
 *   -p / --pattern                   Mask-based generation
 *   -s / --start, -e / --end         Numeric range bounds
 *   -o / --output, -P / --padding    Output path and zero-padding
 *   -z / --compress                  Gzip output
 *   --split-entries, --split-mb      Automatic file splitting
 *   --max-consecutive                Consecutive character filter
 *   --require-digit/upper/lower/special  Mandatory character class filters
 *   -d / --dry-run                   Estimation mode
 *   -h / --help                      Print usage and exit
 */
class ArgParser
{
public:
    class ParseException : public std::runtime_error
    {
    public:
        explicit ParseException(const std::string& message)
            : std::runtime_error(message)
        {}
    };

    ArgParser(int argc, char* argv[]);

    void populate(application::DictConfigBuilder& builder) const;

    static void printUsage();

private:
    int    mArgc;
    char** mArgv;

    std::string        requireNext(int& i, const std::string& flag) const;
    domain::CharsetType parseCharsetType(const std::string& value) const;
};

} // namespace presentation
