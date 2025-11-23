#pragma once

#include "app/application/ICommand.h"
#include "app/core/Dice.h"
#include "app/core/DiceEngine.h"
#include "app/application/ports/IResultVisitor.h"

/*
 * Command "roll" (default)
 * Performs a dice roll
 */
class RollCommand : public ICommand {
private:
    DiceEngine& engine;
    IResultVisitor& view;
    DiceFormula formula;
    RollType type;
    bool animate;
public:
    explicit RollCommand(DiceEngine& e, IResultVisitor& v, DiceFormula f, RollType type, bool a);

    void execute() override;
};