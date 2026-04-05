#include "application/EntryFilter.hpp"

#include <cassert>
#include <iostream>

using namespace application;
using namespace domain;

// ── Helper ────────────────────────────────────────────────────────────────────

static bool accepts(const char* entry, DictConfig config)
{
    return EntryFilter::accepts(entry, config);
}

// ── Empty entry ───────────────────────────────────────────────────────────────

static void testEmptyEntryAlwaysPasses()
{
    DictConfig c;
    c.requireDigit = true;
    c.requireUpper = true;
    assert(accepts("", c) && "Empty entry must always pass.");
}

// ── maxConsecutive ────────────────────────────────────────────────────────────

static void testMaxConsecutivePass()
{
    DictConfig c;
    c.maxConsecutive = 2;
    assert(accepts("aabb",  c) && "Run of 2 should pass with maxConsecutive=2.");
    assert(accepts("abab",  c) && "No runs should pass.");
    assert(accepts("a",     c) && "Single char should pass.");
}

static void testMaxConsecutiveFail()
{
    DictConfig c;
    c.maxConsecutive = 2;
    assert(!accepts("aaa",  c) && "Run of 3 should fail with maxConsecutive=2.");
    assert(!accepts("aaab", c) && "Leading run of 3 should fail.");
    assert(!accepts("baaa", c) && "Trailing run of 3 should fail.");
}

static void testMaxConsecutiveZeroIsUnlimited()
{
    DictConfig c;
    c.maxConsecutive = 0;
    assert(accepts("aaaaaaaaaa", c) && "maxConsecutive=0 should impose no limit.");
}

// ── requireDigit ──────────────────────────────────────────────────────────────

static void testRequireDigit()
{
    DictConfig c;
    c.requireDigit = true;
    assert( accepts("abc1", c) && "Entry with digit should pass.");
    assert( accepts("1",    c) && "Single digit should pass.");
    assert(!accepts("abcd", c) && "Entry without digit should fail.");
}

// ── requireUpper ─────────────────────────────────────────────────────────────

static void testRequireUpper()
{
    DictConfig c;
    c.requireUpper = true;
    assert( accepts("abcD", c) && "Entry with uppercase should pass.");
    assert(!accepts("abcd", c) && "Entry without uppercase should fail.");
    assert(!accepts("1234", c) && "Digits alone should fail requireUpper.");
}

// ── requireLower ─────────────────────────────────────────────────────────────

static void testRequireLower()
{
    DictConfig c;
    c.requireLower = true;
    assert( accepts("ABCd", c) && "Entry with lowercase should pass.");
    assert(!accepts("ABCD", c) && "All-uppercase should fail requireLower.");
}

// ── requireSpecial ────────────────────────────────────────────────────────────

static void testRequireSpecial()
{
    DictConfig c;
    c.requireSpecial = true;
    assert( accepts("abc!", c)  && "Entry with special char should pass.");
    assert( accepts("abc@", c)  && "@ is special and should pass.");
    assert(!accepts("abcd", c)  && "All-alpha should fail requireSpecial.");
    assert(!accepts("abc1", c)  && "Alphanumeric should fail requireSpecial.");
}

// ── Combined filters ──────────────────────────────────────────────────────────

static void testCombinedFilters()
{
    DictConfig c;
    c.requireDigit   = true;
    c.requireUpper   = true;
    c.requireLower   = true;
    c.requireSpecial = true;
    c.maxConsecutive = 2;

    assert( accepts("aA1!", c)  && "Meets all requirements.");
    assert(!accepts("aA1",  c)  && "Missing special should fail.");
    assert(!accepts("AA1!", c)  && "Missing lower should fail.");
    assert(!accepts("aa1!", c)  && "Missing upper should fail.");
    assert(!accepts("aAb!", c)  && "Missing digit should fail.");
    assert(!accepts("aaa1A!", c) && "Run of 3 with otherwise valid entry should fail.");
}

// ── No filters active ─────────────────────────────────────────────────────────

static void testNoFiltersPassesEverything()
{
    DictConfig c; // all filters default to off
    assert(accepts("",           c));
    assert(accepts("aaaa",       c));
    assert(accepts("1234",       c));
    assert(accepts("!@#$",       c));
    assert(accepts("aAbBcCdD1!", c));
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    testEmptyEntryAlwaysPasses();

    testMaxConsecutivePass();
    testMaxConsecutiveFail();
    testMaxConsecutiveZeroIsUnlimited();

    testRequireDigit();
    testRequireUpper();
    testRequireLower();
    testRequireSpecial();

    testCombinedFilters();
    testNoFiltersPassesEverything();

    std::cout << "EntryFilter: all 10 tests passed.\n";
    return 0;
}
