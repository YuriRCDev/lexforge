#include "presentation/ArgParser.hpp"
#include "application/DictConfigBuilder.hpp"

#include <cassert>
#include <iostream>
#include <vector>

using namespace presentation;
using namespace application;

// ── Helper ────────────────────────────────────────────────────────────────────

static domain::DictConfig parseArgs(std::vector<const char*> args)
{
    args.insert(args.begin(), "lexforge");
    DictConfigBuilder builder;
    ArgParser parser(static_cast<int>(args.size()),
                     const_cast<char**>(args.data()));
    parser.populate(builder);
    return builder.build();
}

// ── Basic flags ───────────────────────────────────────────────────────────────

static void testMinMax()
{
    auto c = parseArgs({ "-m", "4", "-M", "8" });
    assert(c.minLength == 4);
    assert(c.maxLength == 8);
}

static void testCharsetAlnum()
{
    auto c = parseArgs({ "-t", "alnum" });
    assert(c.charset == domain::CharsetType::Alphanumeric);
}

static void testOutputPath()
{
    auto c = parseArgs({ "-o", "output.txt" });
    assert(c.outputPath == "output.txt");
}

static void testPaddingWidth()
{
    auto c = parseArgs({ "-P", "8" });
    assert(c.paddingWidth == 8);
}

static void testLongFormMin()
{
    auto c = parseArgs({ "--min", "3", "--max", "6" });
    assert(c.minLength == 3);
    assert(c.maxLength == 6);
}

// ── Numeric range ─────────────────────────────────────────────────────────────

static void testStartEnd()
{
    auto c = parseArgs({ "-s", "0", "-e", "24999999" });
    assert(c.startValue.has_value());
    assert(c.endValue.has_value());
    assert(*c.startValue == 0);
    assert(*c.endValue   == 24999999);
}

static void testLongFormStartEnd()
{
    auto c = parseArgs({ "--start", "1000", "--end", "2000" });
    assert(*c.startValue == 1000);
    assert(*c.endValue   == 2000);
}

// ── Split ─────────────────────────────────────────────────────────────────────

static void testSplitEntries()
{
    auto c = parseArgs({ "--split-entries", "25000000", "-o", "dict.txt" });
    assert(c.splitEntries == 25000000);
}

static void testSplitMb()
{
    auto c = parseArgs({ "--split-mb", "100", "-o", "dict.txt" });
    assert(c.splitBytes == 100ULL * 1024 * 1024);
}

// ── Positional charsets ───────────────────────────────────────────────────────

static void testPositionalCharsets()
{
    auto c = parseArgs({ "--cs1", "abc", "--cs2", "123" });
    assert(c.positionalCharsets[0] == "abc");
    assert(c.positionalCharsets[1] == "123");
    assert(c.positionalCharsets[2].empty());
    assert(c.positionalCharsets[3].empty());
}

// ── Filters ───────────────────────────────────────────────────────────────────

static void testRequireFlags()
{
    auto c = parseArgs({
        "--require-digit",
        "--require-upper",
        "--require-lower",
        "--require-special"
    });
    assert(c.requireDigit);
    assert(c.requireUpper);
    assert(c.requireLower);
    assert(c.requireSpecial);
}

static void testMaxConsecutive()
{
    auto c = parseArgs({ "--max-consecutive", "2" });
    assert(c.maxConsecutive == 2);
}

// ── Dry run ───────────────────────────────────────────────────────────────────

static void testDryRun()
{
    auto c = parseArgs({ "-d" });
    assert(c.dryRun);
}

// ── Error handling ────────────────────────────────────────────────────────────

static void testUnknownFlagThrows()
{
    bool threw = false;
    try { parseArgs({ "--unknown" }); }
    catch (const ArgParser::ParseException&) { threw = true; }
    assert(threw && "Unknown flag should throw ParseException.");
}

static void testMissingArgThrows()
{
    bool threw = false;
    try { parseArgs({ "-m" }); }
    catch (const ArgParser::ParseException&) { threw = true; }
    assert(threw && "Flag with missing argument should throw.");
}

static void testAllCharsetTypes()
{
    const std::vector<std::pair<const char*, domain::CharsetType>> cases = {
        { "numeric", domain::CharsetType::Numeric      },
        { "lower",   domain::CharsetType::AlphaLower   },
        { "upper",   domain::CharsetType::AlphaUpper   },
        { "alpha",   domain::CharsetType::Alpha        },
        { "alnum",   domain::CharsetType::Alphanumeric },
        { "special", domain::CharsetType::Special      },
        { "full",    domain::CharsetType::Full         },
    };

    for (const auto& [name, expected] : cases)
    {
        auto c = parseArgs({ "-t", name });
        assert(c.charset == expected);
    }
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    testMinMax();
    testCharsetAlnum();
    testOutputPath();
    testPaddingWidth();
    testLongFormMin();

    testStartEnd();
    testLongFormStartEnd();

    testSplitEntries();
    testSplitMb();

    testPositionalCharsets();

    testRequireFlags();
    testMaxConsecutive();
    testDryRun();

    testUnknownFlagThrows();
    testMissingArgThrows();
    testAllCharsetTypes();

    std::cout << "ArgParser: all 16 tests passed.\n";
    return 0;
}
