#include "Firefighter.h"
#include "Tile.h"

bool Firefighter::specialAction() {
    Tile* tile = map->getTile(x, y);
    if (!tile) return false;

    auto s = tile->getFireState();

    if (s == FireState::BURNING && AP >= 2) {
        tile->setFireState(FireState::SMOLDERING);
        AP -= 2;
        return true;
    }

    if (s == FireState::SMOLDERING && AP >= 1) {
        tile->setFireState(FireState::SAFE);
        AP -= 1;
        return true;
    }

    return false;
}
