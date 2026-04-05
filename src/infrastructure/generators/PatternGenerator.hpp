#pragma once

#include "domain/DictConfig.hpp"
#include "domain/IGeneratorStrategy.hpp"

#include <string>
#include <vector>

namespace infrastructure
{

/**
 * Generates entries by substituting placeholder tokens in a user-defined mask.
 *
 * Token syntax (compatible with hashcat mask notation):
 *   ?l   lowercase letters a-z
 *   ?u   uppercase letters A-Z
 *   ?d   digits 0-9
 *   ?s   special characters (printable non-alphanumeric ASCII)
 *   ?a   all printable ASCII (?l + ?u + ?d + ?s)
 *   ?1   user-defined charset slot 1 (--cs1)
 *   ?2   user-defined charset slot 2 (--cs2)
 *   ?3   user-defined charset slot 3 (--cs3)
 *   ?4   user-defined charset slot 4 (--cs4)
 *
 * Any character not part of a two-character ?X sequence is emitted verbatim.
 * Example: "Pass?d?d!" generates "Pass00!" through "Pass99!".
 *
 * Algorithm:
 *   The mask is first compiled into a flat token list (buildTokens). Each token
 *   is either a literal character or an expanded charset string. Generation then
 *   performs a depth-first recursive enumeration over the token list
 *   (generateFromTokens), building the current candidate in a reused string to
 *   avoid per-entry allocations. The recursion depth is bounded by the mask
 *   length, which ConfigValidator caps at 32.
 */
class PatternGenerator : public domain::IGeneratorStrategy
{
public:
    void generate(const domain::DictConfig& config, domain::IOutputWriter& writer) override;

private:
    struct Token
    {
        bool        isLiteral     = false;
        char        literalChar   = 0;
        std::string expandedChars;
    };

    std::vector<Token> buildTokens(const std::string& pattern,
                                   const domain::DictConfig& config) const;

    void generateFromTokens(const std::vector<Token>& tokens,
                            size_t tokenIndex,
                            std::string& current,
                            domain::IOutputWriter& writer) const;

    std::string resolveQualifier(char qualifier,
                                 const domain::DictConfig& config) const;
};

} // namespace infrastructure
