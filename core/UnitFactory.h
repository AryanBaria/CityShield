#pragma once
#include <memory>
#include "Unit.h"

enum class UnitType {
    Firefighter,
    Medic,
    Electrician
};

class UnitFactory {
public:
    static std::unique_ptr<Unit> create(
        UnitType type,
        Map* map,
        int x,
        int y,
        int maxAP = 4
    );
};
