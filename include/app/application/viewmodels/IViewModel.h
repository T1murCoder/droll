#pragma once

class IResultVisitor;

class IViewModel {
public:
    virtual ~IViewModel() = default;

    virtual void accept(IResultVisitor& visitor) const = 0;
};