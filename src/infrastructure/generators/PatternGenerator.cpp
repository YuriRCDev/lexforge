#include "PatternGenerator.hpp"
#include "infrastructure/CharsetResolver.hpp"

namespace infrastructure
{

void PatternGenerator::generate(const domain::DictConfig& config, domain::IOutputWriter& writer)
{
    const std::vector<Token> tokens = buildTokens(config.pattern, config);
    std::string current;
    current.reserve(config.pattern.size());
    generateFromTokens(tokens, 0, current, writer);
}

std::vector<PatternGenerator::Token> PatternGenerator::buildTokens(
    const std::string& pattern,
    const domain::DictConfig& config) const
{
    std::vector<Token> tokens;

    for (size_t i = 0; i < pattern.size(); ++i)
    {
        Token token;

        if (pattern[i] == '?' && i + 1 < pattern.size())
        {
            token.isLiteral     = false;
            token.expandedChars = resolveQualifier(pattern[i + 1], config);
            i++;
        }
        else
        {
            token.isLiteral    = true;
            token.literalChar  = pattern[i];
        }

        tokens.push_back(std::move(token));
    }

    return tokens;
}

void PatternGenerator::generateFromTokens(const std::vector<Token>& tokens,
                                           size_t tokenIndex,
                                           std::string& current,
                                           domain::IOutputWriter& writer) const
{
    if (tokenIndex == tokens.size())
    {
        writer.writeLine(current);
        return;
    }

    const Token& token = tokens[tokenIndex];

    if (token.isLiteral)
    {
        current.push_back(token.literalChar);
        generateFromTokens(tokens, tokenIndex + 1, current, writer);
        current.pop_back();
        return;
    }

    for (char ch : token.expandedChars)
    {
        current.push_back(ch);
        generateFromTokens(tokens, tokenIndex + 1, current, writer);
        current.pop_back();
    }
}

std::string PatternGenerator::resolveQualifier(char qualifier,
                                                const domain::DictConfig& config) const
{
    switch (qualifier)
    {
        case 'l': return CharsetResolver::ALPHA_LOWER;
        case 'u': return CharsetResolver::ALPHA_UPPER;
        case 'd': return CharsetResolver::NUMERIC;
        case 's': return CharsetResolver::SPECIAL;
        case 'a': return std::string(CharsetResolver::ALPHA_LOWER)
                       + CharsetResolver::ALPHA_UPPER
                       + CharsetResolver::NUMERIC
                       + CharsetResolver::SPECIAL;

        // ?1–?4 map to user-supplied per-position charsets. ConfigValidator
        // guarantees these slots are non-empty before generation starts, so
        // accessing them here is safe without an additional bounds check.
        case '1': return config.positionalCharsets[0];
        case '2': return config.positionalCharsets[1];
        case '3': return config.positionalCharsets[2];
        case '4': return config.positionalCharsets[3];

        default: return std::string(1, qualifier);
    }
}

} // namespace infrastructure
