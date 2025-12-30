#include "GameState.h"
#include "Incident.h"

GameState::GameState(int w, int h)
    : map(w, h) {}

GameState::~GameState() = default;

Unit& GameState::activeUnit() {
    return *units.at(activeIndex);
}
