#pragma once
#include "app/application/viewmodels/ConcreteViewModels.h"

struct HelpViewModel;
struct RollViewModel;
struct ErrorViewModel;


class IResultVisitor {
public:
    virtual ~IResultVisitor() = default;

    virtual void visit(const RollViewModel& model) = 0;
    virtual void visit(const HelpViewModel& model) = 0;
    virtual void visit(const ErrorViewModel& model) = 0;
};
