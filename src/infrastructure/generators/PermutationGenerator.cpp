#include "PermutationGenerator.hpp"
#include "infrastructure/CharsetResolver.hpp"

#include <algorithm>
#include <string>

namespace infrastructure
{

void PermutationGenerator::generate(const domain::DictConfig& config, domain::IOutputWriter& writer)
{
    std::string charset = CharsetResolver::resolve(config);
    std::sort(charset.begin(), charset.end());

    // Produce all permutations of charset strings whose length falls within
    // [minLength, maxLength]. For each target length a sorted subset is taken
    // and then all its permutations are iterated.
    for (uint8_t length = config.minLength; length <= config.maxLength; ++length)
    {
        if (static_cast<size_t>(length) > charset.size())
            break;

        std::string entry = charset.substr(0, length);

        do
        {
            writer.writeLine(entry);
        }
        while (std::next_permutation(entry.begin(), entry.end()));
    }
}

} // namespace infrastructure
