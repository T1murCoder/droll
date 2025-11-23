#pragma once

#include "app/application/ports/IResultVisitor.h"
#include "app/application/viewmodels/ConcreteViewModels.h"

class ConsoleView : public IResultVisitor {
public:
    void visit(const RollViewModel& model) override;
    void visit(const HelpViewModel& model) override;
    void visit(const ErrorViewModel& model) override;
private:
    void play_roll_animation(int duration_ms) const;
};