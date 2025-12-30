#include <cstdlib>
#include <vector>
#include <memory>

#include "AggressiveFireSpreadStrategy.h"
#include "FireIncident.h"
#include "GameState.h"
#include "Tile.h"

void AggressiveFireSpreadStrategy::apply(GameState& state) {
    // advance existing fires
    for (auto& inc : state.incidents) {
        inc->onTurnEnd(state);
    }

    std::vector<std::pair<int,int>> newFires;

    // chose where fires spread
    for (auto& inc : state.incidents) {
        auto* fire = dynamic_cast<FireIncident*>(inc.get());

        // only burning tile neighbours can spread
        if (!fire || !fire->isBurning()) continue;

        int x = fire->getX();
        int y = fire->getY();

        for (Tile* nb : state.map.getNeighbors(x, y)) {

            // only spread to safe and non water tiles
            if (nb->getFireState() == FireState::SAFE &&
                nb->getTerrain() != TerrainType::WATER) {

                // 25% spread chance
                if ((std::rand() % 100) < 25) {
                    newFires.emplace_back(nb->getX(), nb->getY());
                }
            }
        }
    }

    // new fires
    for (auto& [x, y] : newFires) {
        state.incidents.push_back(std::make_unique<FireIncident>(x, y));
        state.map.getTile(x, y)->setFireState(FireState::SMOLDERING);
    }
}
