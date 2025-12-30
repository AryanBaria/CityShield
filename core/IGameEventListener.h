#pragma once
#include "GameEvent.h"

class IGameEventListener {
public:
    virtual ~IGameEventListener() = default;
    virtual void onGameEvent(const GameEvent& event) = 0;
};
