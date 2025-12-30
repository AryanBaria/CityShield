#pragma once
#include <gmock/gmock.h>
#include "IFireSpreadStrategy.h"

class MockFireSpreadStrategy : public IFireSpreadStrategy {
public:
    MOCK_METHOD(void, apply, (GameState& state), (override));
};
