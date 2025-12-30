#pragma once
#include "Unit.h"
#include "Tile.h"

class Firefighter : public Unit {
public:
    Firefighter(Map* m, int startX, int startY, int maxAP = 4)
        : Unit(m, startX, startY, maxAP) {}
    bool specialAction() override;
};
