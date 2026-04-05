#pragma once

#include "DictConfig.hpp"
#include "IOutputWriter.hpp"

namespace domain
{

/**
 * Contract for all wordlist generation algorithms. Each concrete strategy
 * receives a fully validated DictConfig and a writer, and is solely responsible
 * for producing entries and forwarding them to the writer. Strategies must not
 * perform I/O directly nor validate the config; both concerns belong elsewhere.
 */
class IGeneratorStrategy
{
public:
    virtual ~IGeneratorStrategy() = default;

    virtual void generate(const DictConfig& config, IOutputWriter& writer) = 0;
};

} // namespace domain
