#pragma once

#include <memory>
#include <vector>
#include <string>
#include "app/application/ICommand.h"
#include "app/application/AppContext.h"

// Interface for command factories
class ICommandFactory {
public:
    virtual ~ICommandFactory() = default;

    // Creates a command from the context and an array of arguments
    virtual std::unique_ptr<ICommand> create(const AppContext& ctx, const std::vector<std::string>& args) = 0;
};