#include "presentation/ArgParser.hpp"
#include "presentation/InteractiveCLI.hpp"
#include "application/DictConfigBuilder.hpp"
#include "application/GeneratorService.hpp"
#include "infrastructure/GeneratorStrategyFactory.hpp"
#include "infrastructure/OutputWriterFactory.hpp"

#include <iostream>

int main(int argc, char* argv[])
{
    try
    {
        application::DictConfigBuilder builder;

        if (argc > 1)
        {
            presentation::ArgParser parser(argc, argv);
            parser.populate(builder);
        }
        else
        {
            presentation::InteractiveCLI cli;
            cli.populate(builder);
        }

        const domain::DictConfig config = builder.build();

        auto strategy = infrastructure::GeneratorStrategyFactory::create(config);
        auto writer   = infrastructure::OutputWriterFactory::create(config);

        application::GeneratorService service(std::move(strategy), std::move(writer));
        service.run(config);
    }
    catch (const std::exception& ex)
    {
        std::cerr << "\n[lexforge] Error: " << ex.what() << "\n\n";
        return 1;
    }

    return 0;
}
