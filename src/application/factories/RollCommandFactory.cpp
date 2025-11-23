#include "app/application/factories/RollCommandFactory.h"
#include "app/application/commands/RollCommand.h"
#include "app/core/DiceParser.h"

std::unique_ptr<ICommand> RollCommandFactory::create(
    const AppContext& ctx,
    const std::vector<std::string>& args
) {
    RollType type;
    bool animate = true;
    std::string formula_buffer;

    for (const auto& arg : args) {
        if (arg == "-adv" || arg == "--advantage") {
            type = RollType::ADVANTAGE;
        }
        else if (arg == "-dis" || arg == "--disadvantage") {
            type = RollType::DISADVANTAGE;
        }
        else if (arg == "--no-anim") {
            animate = false;
        }
        else {
            formula_buffer += arg;
        }
    }

    DiceFormula formula;

    if (formula_buffer.empty()) {
        formula.quantity = 1;
        formula.faces = 20;
        formula.modifier = 0;
    } else {
        try {
            formula = DiceParser::parse(formula_buffer);
        } catch (const std::exception&) {
            return nullptr;
        }
    }

    return std::make_unique<RollCommand>(
        ctx.engine,
        ctx.view,
        formula,
        type,
        animate
    );
}