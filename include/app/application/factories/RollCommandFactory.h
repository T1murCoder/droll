#pragma once
#include "app/application/ICommandFactory.h"

class RollCommandFactory : public ICommandFactory {
public:
    std::unique_ptr<ICommand> create(
        const AppContext &ctx,
        const std::vector<std::string> &args
        ) override;
};