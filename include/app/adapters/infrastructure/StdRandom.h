#pragma once
#include <random>
#include "app/core/IRandom.h"

class StdRandom : public IRandom {
public:
    StdRandom();

    int nextInt(int max) override;

private:
    std::mt19937 generator;
};