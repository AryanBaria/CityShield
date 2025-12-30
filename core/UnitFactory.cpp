#include "UnitFactory.h"
#include "Firefighter.h"
#include "Medic.h"
#include "Electrician.h"
// Medic.h, Engineer.h will come later

std::unique_ptr<Unit> UnitFactory::create(
    UnitType type,
    Map* map,
    int x,
    int y,
    int maxAP
) {
    switch (type) {
        case UnitType::Firefighter:
            return std::make_unique<Firefighter>(map, x, y, maxAP);

        case UnitType::Medic:
            return std::make_unique<Medic>(map, x, y, maxAP);

        case UnitType::Electrician:
            return std::make_unique<Electrician>(map, x, y, maxAP);

        default:
            return nullptr;
    }
}
