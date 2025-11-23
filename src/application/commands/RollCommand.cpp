#include "app/application/commands/RollCommand.h"
#include "app/application/viewmodels/ConcreteViewModels.h"

RollCommand::RollCommand(
    DiceEngine &e,
    IResultVisitor &v,
    DiceFormula f,
    RollType t,
    bool a
    ) : engine(e), view(v), formula(f), type(t), animate(a) {}

void RollCommand::execute() {
    RollResult result = engine.roll(formula, type);

    RollViewModel viewModel(result, animate);

    viewModel.accept(view);
}
