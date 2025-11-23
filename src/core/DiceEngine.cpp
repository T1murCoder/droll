#include "app/core/DiceEngine.h"

DiceEngine::DiceEngine(std::unique_ptr<IRandom> randomGenerator) : rng(std::move(randomGenerator)) {}

RollResult DiceEngine::roll(const DiceFormula &diceFormula, RollType type) const {
    RollResult result;
    result.original_request = diceFormula;
    result.total = 0;
    result.type = ResultType::NORMAL;

    // TODO: Add the ability to roll Nd20 with advantage/disadvantage
    bool is_d20_mechanic = (diceFormula.faces == 20 && diceFormula.quantity == 1);

    if (is_d20_mechanic && type != RollType::NORMAL) {

        int roll1 = rng->nextInt(20);
        int roll2 = rng->nextInt(20);

        int kept_val = 0;
        int dropped_val = 0;

        if (type == RollType::ADVANTAGE) {
            kept_val = std::max(roll1, roll2);
            dropped_val = std::min(roll1, roll2);
        } else {
            kept_val = std::min(roll1, roll2);
            dropped_val = std::max(roll1, roll2);
        }

        result.rolls.push_back(kept_val);
        result.dropped.push_back(dropped_val);
        result.total = kept_val;

    } else {

        for (int i = 0; i < diceFormula.quantity; ++i) {
            int val = rng->nextInt(diceFormula.faces);
            result.rolls.push_back(val);
            result.total += val;
        }
    }

    result.total += diceFormula.modifier;

    if (diceFormula.faces == 20 && result.rolls.size() == 1) {
        int natural_roll = result.rolls[0];

        if (natural_roll == 20) {
            result.type = ResultType::CRIT_SUCCESS;
        } else if (natural_roll == 1) {
            result.type = ResultType::CRIT_FAILURE;
        }
    }

    return result;
}
