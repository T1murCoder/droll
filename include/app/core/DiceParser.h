#pragma once

#include <string>
#include "app/core/Dice.h"

class DiceParser {
private:
    DiceParser() = default;
public:
    // Parses a dice-notation string (e.g., "2d6", "1d20+5", "d8")
    static DiceFormula parse(const std::string& str);
};