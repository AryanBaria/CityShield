#pragma once
#include "IFireSpreadStrategy.h"

class BasicFireSpreadStrategy : public IFireSpreadStrategy {
public:
    void apply(GameState& state) override;
};
