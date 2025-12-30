#pragma once
#include "GameState.h"

class IFireSpreadStrategy {
public:
    virtual ~IFireSpreadStrategy() = default;
    virtual void apply(GameState& state) = 0;
};
