#include "app/application/viewmodels/ConcreteViewModels.h"
#include "app/application/ports/IResultVisitor.h"

void RollViewModel::accept(IResultVisitor& visitor) const {
    visitor.visit(*this);
}

void HelpViewModel::accept(IResultVisitor& visitor) const {
    visitor.visit(*this);
}

void ErrorViewModel::accept(IResultVisitor& visitor) const {
    visitor.visit(*this);
}