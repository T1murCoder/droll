#include "app/core/DiceParser.h"
#include <regex>
#include <stdexcept>
#include <algorithm>

DiceFormula DiceParser::parse(const std::string &str) {
    static const std::regex pattern(R"(^\s*(\d*)[dD](\d+)\s*([+-]\s*\d+)?\s*$)");

    std::smatch matches;
    if (!std::regex_match(str, matches, pattern)) {
        throw std::invalid_argument("Invalid dice notation: '" + str + "'. Expected format like '2d6' or '1d20+5'.");
    }

    DiceFormula formula;

    std::string quantity_str = matches[1].str();
    if (quantity_str.empty()) {
        formula.quantity = 1;
    } else {
        formula.quantity = std::stoi(quantity_str);
    }

    formula.faces = std::stoi(matches[2].str());

    std::string modifier_str = matches[3].str();
    if (modifier_str.empty()) {
        formula.modifier = 0;
    } else {
        modifier_str.erase(
            std::remove(modifier_str.begin(), modifier_str.end(), ' '),
            modifier_str.end()
        );
        formula.modifier = std::stoi(modifier_str);
    }

    if (formula.quantity < 0) {
        throw std::invalid_argument("Dice quantity cannot be negative.");
    }
    if (formula.faces <= 0) {
        throw std::invalid_argument("Dice faces must be greater than 0.");
    }

    return formula;
}
