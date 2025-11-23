#pragma once

#include <string>
#include "app/application/viewmodels/IViewModel.h"
#include "app/core/Dice.h"

class IResultVisitor;

struct RollViewModel : public IViewModel {
    RollResult result;
    bool animate;

    RollViewModel(const RollResult& r, bool a)
        : result(r), animate(a) {}

    void accept(IResultVisitor& visitor) const override;
};

struct HelpViewModel : public IViewModel {
    std::string title;
    std::string description;

    std::vector<std::pair<std::string, std::string>> commands_usage;

    HelpViewModel() = default;

    void accept(IResultVisitor& visitor) const override;
};

struct ErrorViewModel : public IViewModel {
    std::string message;
    bool is_critical;

    ErrorViewModel(std::string msg, bool crit = false)
        : message(std::move(msg)), is_critical(crit) {}

    void accept(IResultVisitor& visitor) const override;
};