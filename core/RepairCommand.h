#pragma once
#include "Command.h"

struct RepairCommand : public ICommand {
    int x = 0;
    int y = 0;
    bool prevOutage = false;
    int apSpent = 0;

    bool execute(GameState& s) override;
    void undo(GameState& s) override;
};
