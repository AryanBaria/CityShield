#pragma once
#include "Command.h"

class MoveCommand : public ICommand {
public:
    MoveCommand(int dx, int dy) : dx(dx), dy(dy) {}
    bool execute(GameState& s) override;
    void undo(GameState& s) override;

private:
    int dx, dy;
    int prevX = 0, prevY = 0, apSpent = 0;
};
