#pragma once
#include "Command.h"

class ExtinguishCommand : public ICommand {
public:
    bool execute(GameState& s) override;
    void undo(GameState& s) override;

private:
    int x=0, y=0;
    int apSpent=0;
    int prevState=0; // 0 SAFE, 1 SMOLDERING, 2 BURNING
};
