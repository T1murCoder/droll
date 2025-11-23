#pragma once

class IRandom {
public:
    virtual int nextInt(int max) = 0;
    virtual ~IRandom() = default;
};