#pragma once
#include "Unit.h"

class Medic : public Unit {
public:
    Medic(Map* m, int startX, int startY, int maxAP = 4)
        : Unit(m, startX, startY, maxAP) {}

    bool specialAction() override;
};
