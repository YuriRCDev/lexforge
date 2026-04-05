#include "application/ConfigValidator.hpp"

#include <cassert>
#include <iostream>

using namespace application;
using namespace domain;

// ── Helpers ───────────────────────────────────────────────────────────────────

static bool throws(DictConfig config)
{
    try { ConfigValidator::validate(config); return false; }
    catch (const ConfigValidator::ValidationException&) { return true; }
}

static bool passes(DictConfig config)
{
    return !throws(config);
}

// ── Length range ──────────────────────────────────────────────────────────────

static void testValidConfig()
{
    DictConfig c;
    c.minLength = 4;
    c.maxLength = 8;
    assert(passes(c) && "Valid config should not throw.");
}

static void testMinGreaterThanMax()
{
    DictConfig c;
    c.minLength = 9;
    c.maxLength = 4;
    assert(throws(c) && "minLength > maxLength should throw.");
}

static void testMinLengthZero()
{
    DictConfig c;
    c.minLength = 0;
    c.maxLength = 4;
    assert(throws(c) && "minLength == 0 should throw.");
}

static void testMaxLengthTooLarge()
{
    DictConfig c;
    c.minLength = 1;
    c.maxLength = 33;
    assert(throws(c) && "maxLength > 32 should throw.");
}

// ── Charset ───────────────────────────────────────────────────────────────────

static void testCustomCharsetWithoutChars()
{
    DictConfig c;
    c.charset     = CharsetType::Custom;
    c.customChars = "";
    assert(throws(c) && "Custom charset with empty chars should throw.");
}

static void testCustomCharsetSingleChar()
{
    DictConfig c;
    c.charset     = CharsetType::Custom;
    c.customChars = "a";
    assert(throws(c) && "Custom charset with single char should throw.");
}

static void testCustomCharsetValid()
{
    DictConfig c;
    c.charset     = CharsetType::Custom;
    c.customChars = "ab";
    assert(passes(c) && "Custom charset with two chars should pass.");
}

// ── Pattern ───────────────────────────────────────────────────────────────────

static void testPatternModeWithoutMask()
{
    DictConfig c;
    c.mode    = GenerationMode::Pattern;
    c.pattern = "";
    assert(throws(c) && "Pattern mode without mask should throw.");
}

static void testPatternUnknownQualifier()
{
    DictConfig c;
    c.mode    = GenerationMode::Pattern;
    c.pattern = "?x";
    assert(throws(c) && "Unknown pattern qualifier should throw.");
}

static void testPatternIncompleteToken()
{
    DictConfig c;
    c.mode    = GenerationMode::Pattern;
    c.pattern = "abc?";
    assert(throws(c) && "Incomplete pattern token at end should throw.");
}

static void testPatternPositionalMissingSlot()
{
    DictConfig c;
    c.mode    = GenerationMode::Pattern;
    c.pattern = "?1?d";
    // positionalCharsets[0] is empty by default
    assert(throws(c) && "Pattern referencing empty ?1 slot should throw.");
}

static void testPatternPositionalValid()
{
    DictConfig c;
    c.mode    = GenerationMode::Pattern;
    c.pattern = "?1?d";
    c.positionalCharsets[0] = "abc";
    assert(passes(c) && "Pattern with valid ?1 slot should pass.");
}

static void testPatternKnownQualifiers()
{
    for (char q : {'l', 'u', 'd', 's', 'a'})
    {
        DictConfig c;
        c.mode    = GenerationMode::Pattern;
        c.pattern = std::string("?") + q;
        assert(passes(c) && "Known qualifier should pass.");
    }
}

// ── Numeric range ─────────────────────────────────────────────────────────────

static void testNumericRangeStartGreaterThanEnd()
{
    DictConfig c;
    c.charset     = CharsetType::Numeric;
    c.mode        = GenerationMode::Sequential;
    c.startValue  = 100;
    c.endValue    = 50;
    assert(throws(c) && "start > end should throw.");
}

static void testNumericRangeWithNonNumericCharset()
{
    DictConfig c;
    c.charset    = CharsetType::Alpha;
    c.startValue = 0;
    c.endValue   = 100;
    assert(throws(c) && "Numeric range with non-numeric charset should throw.");
}

static void testNumericRangeWithPatternMode()
{
    DictConfig c;
    c.charset    = CharsetType::Numeric;
    c.mode       = GenerationMode::Pattern;
    c.pattern    = "?d?d";
    c.startValue = 0;
    assert(throws(c) && "Numeric range with pattern mode should throw.");
}

static void testNumericRangeValid()
{
    DictConfig c;
    c.charset    = CharsetType::Numeric;
    c.startValue = 0;
    c.endValue   = 24999999;
    assert(passes(c) && "Valid numeric range should pass.");
}

// ── Split ─────────────────────────────────────────────────────────────────────

static void testSplitBothModesActive()
{
    DictConfig c;
    c.outputPath   = "out.txt";
    c.splitEntries = 1000;
    c.splitBytes   = 1024 * 1024;
    assert(throws(c) && "Both split modes active should throw.");
}

static void testSplitWithoutOutputPath()
{
    DictConfig c;
    c.outputPath   = "";
    c.splitEntries = 1000;
    assert(throws(c) && "Split without output path should throw.");
}

static void testSplitEntriesValid()
{
    DictConfig c;
    c.outputPath   = "out.txt";
    c.splitEntries = 25000000;
    assert(passes(c) && "Valid split-entries config should pass.");
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    // Length range
    testValidConfig();
    testMinGreaterThanMax();
    testMinLengthZero();
    testMaxLengthTooLarge();

    // Charset
    testCustomCharsetWithoutChars();
    testCustomCharsetSingleChar();
    testCustomCharsetValid();

    // Pattern
    testPatternModeWithoutMask();
    testPatternUnknownQualifier();
    testPatternIncompleteToken();
    testPatternPositionalMissingSlot();
    testPatternPositionalValid();
    testPatternKnownQualifiers();

    // Numeric range
    testNumericRangeStartGreaterThanEnd();
    testNumericRangeWithNonNumericCharset();
    testNumericRangeWithPatternMode();
    testNumericRangeValid();

    // Split
    testSplitBothModesActive();
    testSplitWithoutOutputPath();
    testSplitEntriesValid();

    std::cout << "ConfigValidator: all " << 22 << " tests passed.\n";
    return 0;
}
