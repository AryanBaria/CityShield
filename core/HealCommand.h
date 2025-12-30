#pragma once
#include "Command.h"

struct HealCommand : public ICommand {
    int x = 0;
    int y = 0;
    bool prevInjured = false;
    int apSpent = 0;

    bool execute(GameState& s) override;
    void undo(GameState& s) override;
};
