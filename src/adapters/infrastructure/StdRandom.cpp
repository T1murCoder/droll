#include "app/adapters/infrastructure/StdRandom.h"

StdRandom::StdRandom() {
    std::random_device rd;
    generator = std::mt19937(rd());
}

int StdRandom::nextInt(int max) {
    std::uniform_int_distribution<int> distribution(1, max);

    return distribution(generator);
}