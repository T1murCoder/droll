#include "app/application/CommandRegistry.h"

void CommandRegistry::register_factory(const std::string &name, std::shared_ptr<ICommandFactory> factory) {
    factories[name] = factory;
}

std::unique_ptr<ICommand> CommandRegistry::dispatch(const AppContext& ctx, int argc, char* argv[]) {
    auto args = parse_argv(argc, argv);
    std::unique_ptr<ICommand> command = nullptr;

    if (args.empty()) {
        if (factories.count("default")) {
            command = factories["default"]->create(ctx, args);
        }
    } else {
        const std::string& first_arg = args[0];

        if (factories.count(first_arg)) {
            std::vector<std::string> sub_args(args.begin() + 1, args.end());
            command = factories[first_arg]->create(ctx, sub_args);
        }
        else {
            if (factories.count("default")) {
                command = factories["default"]->create(ctx, args);
            }
        }
    }

    if (!command && factories.count("help")) {
        return factories["help"]->create(ctx, {});
    }

    return command;
}

std::vector<std::string> CommandRegistry::parse_argv(int argc, char* argv[]) const {
    std::vector<std::string> res;
    if (argc > 1) {
        res.reserve(argc - 1);
        for (int i = 1; i < argc; ++i) {
            res.emplace_back(argv[i]);
        }
    }
    return res;
}