#include "app/application/factories/HelpCommandFactory.h"
#include "app/application/commands/HelpCommand.h"

std::unique_ptr<ICommand> HelpCommandFactory::create(
    const AppContext& ctx, 
    const std::vector<std::string>&
) {
    return std::make_unique<HelpCommand>(ctx.view);
}