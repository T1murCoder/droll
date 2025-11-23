#pragma once

#include "app/core/DiceEngine.h"
#include "app/application/ports/IResultVisitor.h"

struct AppContext {
    DiceEngine& engine;
    IResultVisitor& view;
};