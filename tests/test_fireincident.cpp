#include <gtest/gtest.h>
#include "FireIncident.h"
#include "GameState.h"

TEST(FireIncidentTest, NewFireStartsBurning) {
    GameState state(5,5);
    FireIncident fire(2, 3);
    EXPECT_FALSE(fire.isBurning());
    EXPECT_FALSE(fire.isResolved());
}

TEST(FireIncidentTest, FireDoesNotResolveWithoutIntervention) {
    GameState state(5,5);
    FireIncident fire(2,2);

    fire.onTurnEnd(state);
    fire.onTurnEnd(state);
    fire.onTurnEnd(state);

    EXPECT_FALSE(fire.isResolved());
}
