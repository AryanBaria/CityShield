// base interface for the Command pattern.
#pragma once
struct GameState;

struct ICommand {
    virtual ~ICommand() = default;
    virtual bool execute(GameState& s) = 0;
    virtual void undo(GameState& s) = 0;
};
