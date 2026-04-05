#include "ArgParser.hpp"
#include "ConsoleUtils.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace presentation
{

ArgParser::ArgParser(int argc, char* argv[])
    : mArgc(argc)
    , mArgv(argv)
{}

void ArgParser::populate(application::DictConfigBuilder& builder) const
{
    for (int i = 1; i < mArgc; ++i)
    {
        const std::string flag(mArgv[i]);

        if (flag == "-h" || flag == "--help")
        {
            printUsage();
            std::exit(0);
        }
        else if (flag == "-m" || flag == "--min")
        {
            builder.minLength(static_cast<uint8_t>(std::stoul(requireNext(i, flag))));
        }
        else if (flag == "-M" || flag == "--max")
        {
            builder.maxLength(static_cast<uint8_t>(std::stoul(requireNext(i, flag))));
        }
        else if (flag == "-t" || flag == "--charset")
        {
            builder.charset(parseCharsetType(requireNext(i, flag)));
        }
        else if (flag == "-c" || flag == "--chars")
        {
            builder.customChars(requireNext(i, flag));
        }
        else if (flag == "-p" || flag == "--pattern")
        {
            builder.pattern(requireNext(i, flag));
        }
        else if (flag == "--cs1") { builder.positionalCharset(0, requireNext(i, flag)); }
        else if (flag == "--cs2") { builder.positionalCharset(1, requireNext(i, flag)); }
        else if (flag == "--cs3") { builder.positionalCharset(2, requireNext(i, flag)); }
        else if (flag == "--cs4") { builder.positionalCharset(3, requireNext(i, flag)); }
        else if (flag == "-s" || flag == "--start")
        {
            builder.startValue(std::stoull(requireNext(i, flag)));
        }
        else if (flag == "-e" || flag == "--end")
        {
            builder.endValue(std::stoull(requireNext(i, flag)));
        }
        else if (flag == "-o" || flag == "--output")
        {
            builder.outputPath(requireNext(i, flag));
        }
        else if (flag == "-P" || flag == "--padding")
        {
            builder.paddingWidth(static_cast<uint8_t>(std::stoul(requireNext(i, flag))));
        }
        else if (flag == "-z" || flag == "--compress")
        {
            builder.compressOutput(true);
        }
        else if (flag == "--split-entries")
        {
            builder.splitEntries(std::stoull(requireNext(i, flag)));
        }
        else if (flag == "--split-mb")
        {
            builder.splitBytes(std::stoull(requireNext(i, flag)) * 1024ULL * 1024ULL);
        }
        else if (flag == "--max-consecutive")
        {
            builder.maxConsecutive(static_cast<uint8_t>(std::stoul(requireNext(i, flag))));
        }
        else if (flag == "--require-digit")   { builder.requireDigit(true); }
        else if (flag == "--require-upper")   { builder.requireUpper(true); }
        else if (flag == "--require-lower")   { builder.requireLower(true); }
        else if (flag == "--require-special") { builder.requireSpecial(true); }
        else if (flag == "-d" || flag == "--dry-run")
        {
            builder.dryRun(true);
        }
        else
        {
            throw ParseException("Unknown flag: " + flag + ". Use --help for usage.");
        }
    }
}

void ArgParser::printUsage()
{
    std::cout
        << "\nLexforge" << ConsoleUtils::DASH << "wordlist generator\n"
        << ConsoleUtils::SEPARATOR << "\n"
        << "Usage: lexforge [options]\n\n"
        << "  Entry length:\n"
        << "    -m / --min           <uint>   Minimum entry length            (default: 1)\n"
        << "    -M / --max           <uint>   Maximum entry length            (default: 8)\n\n"
        << "  Character sets:\n"
        << "    -t / --charset       <type>   numeric lower upper alpha alnum\n"
        << "                                  special full custom            (default: numeric)\n"
        << "    -c / --chars         <str>    Custom character string\n"
        << "    --cs1 .. --cs4       <str>    Per-position charsets for ?1-?4 in patterns\n\n"
        << "  Generation:\n"
        << "    -p / --pattern       <mask>   Mask: ?l ?u ?d ?s ?a ?1-?4\n"
        << "    -s / --start         <uint>   Numeric range start (inclusive)\n"
        << "    -e / --end           <uint>   Numeric range end   (inclusive)\n\n"
        << "  Output:\n"
        << "    -o / --output        <path>   Output file (stdout if omitted)\n"
        << "    -P / --padding       <uint>   Zero-padding width\n"
        << "    -z / --compress               Enable gzip output\n"
        << "    --split-entries      <uint>   Split into files of N entries\n"
        << "    --split-mb           <uint>   Split into files of N megabytes\n\n"
        << "  Filters:\n"
        << "    --max-consecutive    <uint>   Reject runs longer than N identical chars\n"
        << "    --require-digit               Reject entries with no digit\n"
        << "    --require-upper               Reject entries with no uppercase letter\n"
        << "    --require-lower               Reject entries with no lowercase letter\n"
        << "    --require-special             Reject entries with no special character\n\n"
        << "  Other:\n"
        << "    -d / --dry-run                Estimate entry count and size, do not write\n"
        << "    -h / --help                   Show this help\n\n"
        << "  Examples:\n"
        << "    lexforge -s 0 -e 24999999 -P 8 -o numbers_00000000_24999999.txt\n"
        << "    lexforge -s 0 -e 99999999 -P 8 --split-entries 25000000 -o dict.txt\n"
        << "    lexforge -p ?1?u?d?d --cs1 \"!@#\" -o out.txt\n"
        << "    lexforge -m 8 -M 8 -t alnum --require-digit --require-upper --dry-run\n\n";
}

std::string ArgParser::requireNext(int& i, const std::string& flag) const
{
    if (i + 1 >= mArgc)
        throw ParseException("Flag " + flag + " requires an argument.");

    return std::string(mArgv[++i]);
}

domain::CharsetType ArgParser::parseCharsetType(const std::string& value) const
{
    if (value == "numeric") return domain::CharsetType::Numeric;
    if (value == "lower")   return domain::CharsetType::AlphaLower;
    if (value == "upper")   return domain::CharsetType::AlphaUpper;
    if (value == "alpha")   return domain::CharsetType::Alpha;
    if (value == "alnum")   return domain::CharsetType::Alphanumeric;
    if (value == "special") return domain::CharsetType::Special;
    if (value == "full")    return domain::CharsetType::Full;
    if (value == "custom")  return domain::CharsetType::Custom;

    throw ParseException("Unknown charset type: '" + value + "'. "
                         "Valid values: numeric lower upper alpha alnum special full custom.");
}

} // namespace presentation
