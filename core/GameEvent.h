#pragma once
#include <string>

enum class GameEventType {
    Move,
    Extinguish,
    Repair,
    Heal,
    FireSpread,
    TurnEnd,
    Undo,
    GameWon,
    GameLost,
    Injury,
    PowerOutage
};

struct GameEvent {
    GameEventType type;
    std::string message;
};
