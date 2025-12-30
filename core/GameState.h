#pragma once

#include <vector>
#include <memory>

#include "Map.h"
#include "Unit.h"

class Incident;  // forward declaration ONLY

struct GameState {
    Map map;
    std::vector<std::unique_ptr<Unit>> units;
    std::vector<std::unique_ptr<Incident>> incidents;

    int activeIndex = 0;
    int turn = 1;
    int score = 0;

    GameState(int w = 15, int h = 15);
    ~GameState();

    // move-only (CRITICAL)
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;
    GameState(GameState&&) = default;
    GameState& operator=(GameState&&) = default;

    Unit& activeUnit();
};
