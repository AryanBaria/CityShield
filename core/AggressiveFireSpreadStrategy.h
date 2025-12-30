#pragma once

#include "IFireSpreadStrategy.h"

// hard mode fire behavior: faster and wider spread
class AggressiveFireSpreadStrategy : public IFireSpreadStrategy {
public:
    void apply(GameState& state) override;
};
