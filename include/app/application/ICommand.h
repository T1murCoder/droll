#pragma once

#include <memory>
#include <string>
#include "app/application/AppContext.h"

// Command interface
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
};