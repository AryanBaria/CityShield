#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "GameController.h"
#include "GameState.h"
#include "UnitFactory.h"
#include "mocks/MockFireSpreadStrategy.h"

using ::testing::_;
using ::testing::Exactly;

TEST(GameControllerMockTest, EndTurnInvokesFireStrategyOnce) {
    // Arrange
    GameState state(5,5);

    // Add a unit so activeUnit() is valid
    state.units.push_back(
        UnitFactory::create(UnitType::Firefighter, &state.map, 0, 0, 3)
    );

    GameController controller(std::move(state));

    auto mockStrategy = std::make_unique<MockFireSpreadStrategy>();
    MockFireSpreadStrategy* rawPtr = mockStrategy.get();

    controller.setFireStrategy(std::move(mockStrategy));

    EXPECT_CALL(*rawPtr, apply(_))
        .Times(Exactly(1));

    // Act
    controller.endTurn();

    // Assert handled by EXPECT_CALL
}
