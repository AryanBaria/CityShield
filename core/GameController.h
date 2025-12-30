#pragma once

#include <vector>
#include <memory>

#include "GameState.h"
#include "Command.h"
#include "EventBus.h"

class IFireSpreadStrategy;

class GameController {
public:
    explicit GameController(GameState&& s);
    ~GameController();

    // move-only controller
    GameController(const GameController&) = delete;
    GameController& operator=(const GameController&) = delete;
    GameController(GameController&&) = default;
    GameController& operator=(GameController&&) = default;

    GameState& state();

    bool moveActive(int dx, int dy);
    bool extinguish();
    bool repair();
    bool heal();
    bool undo();
    void endTurn();
    void setFireStrategy(std::unique_ptr<IFireSpreadStrategy> strat);

    EventBus& events();

private:
    GameState gs;
    std::vector<std::unique_ptr<ICommand>> undoStack;
    std::unique_ptr<IFireSpreadStrategy> fireStrategy;
    EventBus eventBus;
};
