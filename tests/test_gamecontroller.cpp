#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "GameController.h"
#include "GameState.h"
#include "UnitFactory.h"
#include "FireIncident.h"
#include "mocks/MockFireSpreadStrategy.h"

using ::testing::Exactly;

TEST(GameControllerTest, EndTurnCallsFireStrategyOnce) {
    GameState state(5,5);

    // Add a unit so activeUnit() is valid
    state.units.push_back(UnitFactory::create(UnitType::Firefighter, &state.map, 0, 0, 6));

    GameController controller(std::move(state));

    auto mockStrategy = std::make_unique<MockFireSpreadStrategy>();
    MockFireSpreadStrategy* raw = mockStrategy.get();

    controller.setFireStrategy(std::move(mockStrategy));

    EXPECT_CALL(*raw, apply(::testing::_)).Times(Exactly(1));

    controller.endTurn();
}
