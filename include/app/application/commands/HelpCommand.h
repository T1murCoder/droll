#pragma once

#include "app/application/ICommand.h"
#include "app/application/ports/IResultVisitor.h"
#include <memory>

class HelpCommand : public ICommand {
private:
    IResultVisitor& view;

public:
    explicit HelpCommand(IResultVisitor& v);

    void execute() override;
};