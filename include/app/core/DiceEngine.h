#pragma once

#include <memory>
#include "IRandom.h"
#include "Dice.h"

class DiceEngine {
private:
    std::unique_ptr<IRandom> rng;
public:
    explicit DiceEngine(std::unique_ptr<IRandom> randomGenerator);

    RollResult roll(const DiceFormula& diceFormula, RollType type = RollType::NORMAL) const;
};