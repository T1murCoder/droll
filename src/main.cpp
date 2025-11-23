#include <iostream>
#include <memory>
#include <vector>

// Domain
#include "app/core/DiceEngine.h"

// Application
#include "app/application/AppContext.h"
#include "app/application/CommandRegistry.h"
#include "app/application/commands/HelpCommand.h" // For explicit fallback

// Factories
#include "app/application/factories/RollCommandFactory.h"
#include "app/application/factories/HelpCommandFactory.h"

// Adapters
#include "app/adapters/infrastructure/StdRandom.h"
#include "app/adapters/ui/ConsoleView.h"

int main(int argc, char* argv[]) {
    try {
        auto random_gen = std::make_unique<StdRandom>();

        // Adapters
        ConsoleView view;

        // Core
        DiceEngine engine(std::move(random_gen));

        // Context
        AppContext ctx { engine, view };

        // Application layer
        CommandRegistry registry;

        // Factoriese
        auto rollFactory = std::make_shared<RollCommandFactory>();
        auto helpFactory = std::make_shared<HelpCommandFactory>();

        // Register commands
        // "roll" -> Explicit dice roll
        registry.register_factory("roll", rollFactory);

        // "help" -> help
        registry.register_factory("help", helpFactory);

        // Alias for help (needed for ./roller -h)
        registry.register_factory("-h", helpFactory);
        registry.register_factory("--help", helpFactory);

        // "default" -> default behaviour (for formulas like "2d6" or empty args)
        registry.register_factory("default", rollFactory);

        // Dispatch
        std::unique_ptr<ICommand> command = registry.dispatch(ctx, argc, argv);

        if (command) {
            command->execute();
        } else {
            ErrorViewModel error("Internal Error: Failed to create command.", true);
            view.visit(error);
            return 1;
        }

    } catch (const std::exception& e) {
        std::cerr << "Critical Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Critical Error: Unknown exception occurred." << std::endl;
        return 1;
    }

    return 0;
}