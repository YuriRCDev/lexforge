#pragma once

#include "domain/DictConfig.hpp"
#include "domain/IGeneratorStrategy.hpp"

#include <memory>

namespace infrastructure
{

/**
 * Instantiates the correct IGeneratorStrategy implementation based on the
 * GenerationMode field of the provided config. This is the single point where
 * the mode-to-strategy mapping is defined, keeping main.cpp and
 * GeneratorService free of concrete strategy types.
 */
class GeneratorStrategyFactory
{
public:
    static std::unique_ptr<domain::IGeneratorStrategy> create(const domain::DictConfig& config);
};

} // namespace infrastructure
