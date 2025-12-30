#include "BasicFireSpreadStrategy.h"
#include "Incident.h"
#include "FireIncident.h"
#include "Map.h"
#include "Tile.h"

void BasicFireSpreadStrategy::apply(GameState& state) {
    // advance existing incidents
    for (auto& inc : state.incidents) {
        inc->onTurnEnd(state);
    }

    // collect new fires (do NOT add while iterating)
    std::vector<std::pair<int,int>> newFires;

    for (auto& inc : state.incidents) {
        auto* fire = dynamic_cast<FireIncident*>(inc.get());
        if (!fire || !fire->isBurning()) continue;

        int x = fire->getX();
        int y = fire->getY();

        for (Tile* nb : state.map.getNeighbors(x, y)) {
            if (nb->getFireState() == FireState::SAFE &&
                nb->getTerrain() != TerrainType::WATER) {
                newFires.emplace_back(nb->getX(), nb->getY());
                break; // spread to ONE neighbor max
            }
        }
    }

    // add new fire incidents
    for (auto& [x, y] : newFires) {
        state.incidents.push_back(std::make_unique<FireIncident>(x, y));
        state.map.getTile(x,y)->setFireState(FireState::SMOLDERING);
    }
}
