#include "InteractiveCLI.hpp"
#include "ConsoleUtils.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace presentation
{

void InteractiveCLI::populate(application::DictConfigBuilder& builder) const
{
    std::cout << "\nLexforge" << ConsoleUtils::DASH << "interactive mode\n"
              << ConsoleUtils::SEPARATOR << "\n"
              << "Press Enter to accept the value shown in [brackets].\n\n";

    builder.minLength(promptUint8("Minimum entry length", 1));
    builder.maxLength(promptUint8("Maximum entry length", 8));

    const domain::CharsetType charset = promptCharset();
    builder.charset(charset);

    if (charset == domain::CharsetType::Custom)
        builder.customChars(prompt("Custom character string", ""));

    const domain::GenerationMode mode = promptMode();
    builder.mode(mode);

    if (mode == domain::GenerationMode::Pattern)
    {
        builder.pattern(prompt("Pattern mask (e.g. ?u?l?l?d?d)", ""));
        promptPositionalCharsets(builder);
    }

    builder.paddingWidth(promptUint8("Zero-padding width (0 to disable)", 0));

    if (charset == domain::CharsetType::Numeric && mode == domain::GenerationMode::Sequential)
    {
        if (promptBool("Limit to a numeric range?", false))
        {
            const std::string startStr = prompt("Start value (inclusive)", "0");
            const std::string endStr   = prompt("End value (inclusive)", "");

            if (!startStr.empty()) builder.startValue(std::stoull(startStr));
            if (!endStr.empty())   builder.endValue(std::stoull(endStr));
        }
    }

    promptSplitOptions(builder);
    promptFilterOptions(builder);

    builder.dryRun(promptBool("Dry run? (estimate only, do not write)", false));

    const std::string output = prompt("Output file path (empty for stdout)", "");
    builder.outputPath(output);

    if (!output.empty())
        builder.compressOutput(promptBool("Compress output with gzip?", false));

    std::cout << "\n";
}

void InteractiveCLI::promptPositionalCharsets(application::DictConfigBuilder& builder) const
{
    std::cout << "\n  Positional charsets (?1-?4) — leave empty to skip:\n";

    for (int i = 0; i < 4; ++i)
    {
        const std::string label = "  Charset ?" + std::to_string(i + 1);
        const std::string value = prompt(label, "");

        if (!value.empty())
            builder.positionalCharset(static_cast<size_t>(i), value);
    }
}

void InteractiveCLI::promptSplitOptions(application::DictConfigBuilder& builder) const
{
    if (!promptBool("Split output into multiple files?", false))
        return;

    std::cout << "\n  Split mode:\n"
              << "    1) By entry count\n"
              << "    2) By file size (MB)\n";

    const std::string choice = prompt("  Choice", "1");

    if (choice == "2")
    {
        const std::string mb = prompt("Max file size in MB", "100");
        builder.splitBytes(std::stoull(mb) * 1024ULL * 1024ULL);
    }
    else
    {
        const std::string count = prompt("Max entries per file", "1000000");
        builder.splitEntries(std::stoull(count));
    }
}

void InteractiveCLI::promptFilterOptions(application::DictConfigBuilder& builder) const
{
    if (!promptBool("Apply output filters?", false))
        return;

    std::cout << "\n  Filters (press Enter to skip each):\n";

    const std::string maxCons = prompt("Max consecutive identical chars (0 = off)", "0");
    if (!maxCons.empty() && maxCons != "0")
        builder.maxConsecutive(static_cast<uint8_t>(std::stoul(maxCons)));

    builder.requireDigit(promptBool("Require at least one digit?", false));
    builder.requireUpper(promptBool("Require at least one uppercase letter?", false));
    builder.requireLower(promptBool("Require at least one lowercase letter?", false));
    builder.requireSpecial(promptBool("Require at least one special character?", false));
}

std::string InteractiveCLI::prompt(const std::string& question,
                                    const std::string& defaultValue) const
{
    if (defaultValue.empty())
        std::cout << "  " << question << ": ";
    else
        std::cout << "  " << question << " [" << defaultValue << "]: ";

    std::string input;
    std::getline(std::cin, input);

    return input.empty() ? defaultValue : input;
}

bool InteractiveCLI::promptBool(const std::string& question, bool defaultValue) const
{
    const std::string hint = defaultValue ? "Y/n" : "y/N";
    std::cout << "  " << question << " [" << hint << "]: ";

    std::string input;
    std::getline(std::cin, input);

    if (input.empty())
        return defaultValue;

    return input == "y" || input == "Y";
}

uint8_t InteractiveCLI::promptUint8(const std::string& question, uint8_t defaultValue) const
{
    const std::string raw = prompt(question, std::to_string(defaultValue));

    try
    {
        const unsigned long value = std::stoul(raw);

        if (value > 255)
            throw std::out_of_range("value exceeds uint8 range");

        return static_cast<uint8_t>(value);
    }
    catch (const std::exception&)
    {
        std::cerr << "  Invalid number, using default (" << static_cast<int>(defaultValue) << ").\n";
        return defaultValue;
    }
}

domain::CharsetType InteractiveCLI::promptCharset() const
{
    std::cout << "\n  Charset type:\n"
              << "    1) numeric   (0-9)\n"
              << "    2) lower     (a-z)\n"
              << "    3) upper     (A-Z)\n"
              << "    4) alpha     (a-z A-Z)\n"
              << "    5) alnum     (0-9 a-z A-Z)\n"
              << "    6) special   (!#$...)\n"
              << "    7) full      (all printable ASCII)\n"
              << "    8) custom    (user-defined)\n";

    const std::string choice = prompt("  Choice", "1");

    if (choice == "2") return domain::CharsetType::AlphaLower;
    if (choice == "3") return domain::CharsetType::AlphaUpper;
    if (choice == "4") return domain::CharsetType::Alpha;
    if (choice == "5") return domain::CharsetType::Alphanumeric;
    if (choice == "6") return domain::CharsetType::Special;
    if (choice == "7") return domain::CharsetType::Full;
    if (choice == "8") return domain::CharsetType::Custom;

    return domain::CharsetType::Numeric;
}

domain::GenerationMode InteractiveCLI::promptMode() const
{
    std::cout << "\n  Generation mode:\n"
              << "    1) sequential   (ordered iteration)\n"
              << "    2) permutation  (all orderings without repetition)\n"
              << "    3) pattern      (hashcat-style mask)\n";

    const std::string choice = prompt("  Choice", "1");

    if (choice == "2") return domain::GenerationMode::Permutation;
    if (choice == "3") return domain::GenerationMode::Pattern;

    return domain::GenerationMode::Sequential;
}

} // namespace presentation
