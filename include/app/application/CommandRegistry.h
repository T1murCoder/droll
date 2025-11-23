#pragma once
#include <map>
#include <memory>
#include <string>

#include "app/application/ICommandFactory.h"

// Registry of command factories
class CommandRegistry {
public:
    void register_factory(const std::string& name, std::shared_ptr<ICommandFactory> factory);

    std::unique_ptr<ICommand> dispatch(const AppContext& ctx, int argc, char* argv[]);
private:
    std::map<std::string, std::shared_ptr<ICommandFactory>> factories;

    std::vector<std::string> parse_argv(int argc, char* argv[]) const;
};
