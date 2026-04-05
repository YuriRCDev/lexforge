#include "GeneratorStrategyFactory.hpp"
#include "generators/SequentialGenerator.hpp"
#include "generators/PermutationGenerator.hpp"
#include "generators/PatternGenerator.hpp"

#include <stdexcept>

namespace infrastructure
{

std::unique_ptr<domain::IGeneratorStrategy> GeneratorStrategyFactory::create(const domain::DictConfig& config)
{
    switch (config.mode)
    {
        case domain::GenerationMode::Sequential:
            return std::make_unique<SequentialGenerator>();

        case domain::GenerationMode::Permutation:
            return std::make_unique<PermutationGenerator>();

        case domain::GenerationMode::Pattern:
            return std::make_unique<PatternGenerator>();
    }

    throw std::logic_error("GeneratorStrategyFactory: unhandled GenerationMode.");
}

} // namespace infrastructure
