#include "EventBus.h"

void EventBus::subscribe(IGameEventListener* listener) {
    listeners.push_back(listener);
}

void EventBus::publish(const GameEvent& event) {
    for (auto* l : listeners) {
        l->onGameEvent(event);
    }
}
