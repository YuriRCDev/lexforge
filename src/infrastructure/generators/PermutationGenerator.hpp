#pragma once

#include "domain/IGeneratorStrategy.hpp"

namespace infrastructure
{

/**
 * Generates all permutations of the resolved charset without repetition.
 * For a charset of N characters this produces N! entries, so it is only
 * practical for small charsets. The strategy uses std::next_permutation
 * internally and therefore requires the charset to be sorted, which
 * CharsetResolver guarantees for all predefined types.
 */
class PermutationGenerator : public domain::IGeneratorStrategy
{
public:
    void generate(const domain::DictConfig& config, domain::IOutputWriter& writer) override;
};

} // namespace infrastructure
