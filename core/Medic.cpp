#include "Medic.h"
#include "Tile.h"

bool Medic::specialAction() {
    Tile* tile = map->getTile(x, y);
    if (!tile) return false;

    if (tile->hasInjured() && AP >= 1) {
        tile->setInjured(false);
        AP -= 1;
        return true;
    }

    return false;
}
