#include "Electrician.h"
#include "Tile.h"

bool Electrician::specialAction() {
    Tile* t = map->getTile(x, y);
    if (!t) return false;

    if (t->hasPowerOutage() && AP >= 1) {
        t->setPowerOutage(false);
        AP -= 1;
        return true;
    }
    return false;
}
