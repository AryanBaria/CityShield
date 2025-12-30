#pragma once
#include "Unit.h"

class Electrician : public Unit {
public:
    Electrician(Map* m, int startX, int startY, int maxAP = 4)
        : Unit(m, startX, startY, maxAP) {}

    bool specialAction() override;
};
