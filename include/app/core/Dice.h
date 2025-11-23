#pragma once
#include <vector>

enum class RollType {
    NORMAL,
    ADVANTAGE,
    DISADVANTAGE
};

struct DiceFormula {
    int quantity = 1;
    int faces = 20;
    int modifier = 0;
};

enum class ResultType {
    NORMAL,
    CRIT_SUCCESS,
    CRIT_FAILURE
};

struct RollResult {
    int total;
    std::vector<int> rolls;
    std::vector<int> dropped;
    ResultType type = ResultType::NORMAL;
    DiceFormula original_request;
};