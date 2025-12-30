#pragma once
#include <vector>
#include "IGameEventListener.h"

class EventBus {
public:
    void subscribe(IGameEventListener* listener);
    void publish(const GameEvent& event);

private:
    std::vector<IGameEventListener*> listeners;
};
