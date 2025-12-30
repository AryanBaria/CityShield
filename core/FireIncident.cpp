#include "FireIncident.h"
#include "GameState.h"
#include "Firefighter.h"
#include "Tile.h"

FireIncident::FireIncident(int x, int y)
    : x(x), y(y) {}

void FireIncident::onTurnEnd(GameState& state) {
    Tile* t = state.map.getTile(x, y);
    if (!t) return;

    turnsAlive++;

    // Smoldering lasts 2 turns before becoming burning
    if (intensity == 1 && turnsAlive >= 2) {
        intensity = 2;
        t->setFireState(FireState::BURNING);
    }

    // Burning stays burning until resolved
    if (intensity == 2) {
        t->setFireState(FireState::BURNING);

        // Burning buildings injure civilians
        if (t->getTerrain() == TerrainType::BUILDING) {
            t->setInjured(true);
        }

        // Burning buildings cause power outages
        if (t->getTerrain() == TerrainType::BUILDING) {
            t->setPowerOutage(true);
        }
    }
}

bool FireIncident::resolve(Unit& unit, GameState& state) {
    auto* ff = dynamic_cast<Firefighter*>(&unit);
    if (!ff) return false;

    Tile* t = state.map.getTile(x, y);
    if (!t) return false;

    if (intensity == 2 && unit.getAP() >= 2) {
        intensity = 1;
        turnsAlive = 0;
        t->setFireState(FireState::SMOLDERING);
        unit.addAP(-2);
        state.score += 1;
        return true;
    }

    if (intensity == 1 && unit.getAP() >= 1) {
        intensity = 0;
        t->setFireState(FireState::SAFE);
        unit.addAP(-1);
        state.score += 2;
        return true;
    }

    return false;
}

bool FireIncident::isBurning() const {
    return intensity == 2;
}

bool FireIncident::isResolved() const {
    return intensity == 0;
}
