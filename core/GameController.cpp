#include "GameController.h"

#include "MoveCommand.h"
#include "ExtinguishCommand.h"
#include "RepairCommand.h"
#include "HealCommand.h"

#include "GameState.h"
#include "Incident.h"
#include "FireIncident.h"
#include "IFireSpreadStrategy.h"

#include "Firefighter.h"
#include "Medic.h"
#include "Electrician.h"
#include "Tile.h"

#include <algorithm>
#include <cstdlib>
#include <utility>

// destructor
GameController::~GameController() = default;

// strategy injection
void GameController::setFireStrategy(std::unique_ptr<IFireSpreadStrategy> strat) {
    fireStrategy = std::move(strat);
}

// constructor
GameController::GameController(GameState&& s)
    : gs(std::move(s)) {}

// state access
GameState& GameController::state() {
    return gs;
}

// commands
bool GameController::moveActive(int dx, int dy) {
    auto cmd = std::make_unique<MoveCommand>(dx, dy);
    if (cmd->execute(gs)) {
        undoStack.push_back(std::move(cmd));
        eventBus.publish({ GameEventType::Move, "Unit moved" });
        return true;
    }
    return false;
}

bool GameController::extinguish() {
    auto cmd = std::make_unique<ExtinguishCommand>();
    if (cmd->execute(gs)) {
        undoStack.push_back(std::move(cmd));
        eventBus.publish({ GameEventType::Extinguish, "Fire extinguished" });
        return true;
    }
    eventBus.publish({ GameEventType::Extinguish, "No fire here" });
    return false;
}

bool GameController::repair() {
    auto cmd = std::make_unique<RepairCommand>();
    if (cmd->execute(gs)) {
        undoStack.push_back(std::move(cmd));
        eventBus.publish({ GameEventType::Repair, "Power restored" });
        return true;
    }
    eventBus.publish({ GameEventType::Repair, "No outage here" });
    return false;
}

bool GameController::heal() {
    auto cmd = std::make_unique<HealCommand>();
    if (cmd->execute(gs)) {
        undoStack.push_back(std::move(cmd));
        eventBus.publish({ GameEventType::Heal, "Civilian treated" });
        return true;
    }
    eventBus.publish({ GameEventType::Heal, "No injured civilians here" });
    return false;
}

bool GameController::undo() {
    if (undoStack.empty()) return false;
    auto cmd = std::move(undoStack.back());
    undoStack.pop_back();
    cmd->undo(gs);
    eventBus.publish({ GameEventType::Undo, "Action undone" });
    return true;
}

// turn handling
void GameController::endTurn() {

    // Fire spreads ONLY if firefighter
    if (fireStrategy && dynamic_cast<Firefighter*>(&gs.activeUnit())) {
        fireStrategy->apply(gs);
        eventBus.publish({ GameEventType::FireSpread, "Fire activity updated" });
    }

    // Spawn role-specific emergencies
    for (int y = 0; y < gs.map.getHeight(); ++y) {
        for (int x = 0; x < gs.map.getWidth(); ++x) {
            Tile* t = gs.map.getTile(x, y);
            if (!t) continue;

            // Injuries ONLY for Medic
            if (dynamic_cast<Medic*>(&gs.activeUnit())) {
                if (t->getTerrain() == TerrainType::BUILDING &&
                    !t->hasInjured() &&
                    std::rand() % 3 == 0) { // ~33%
                    t->setInjured(true);
                    eventBus.publish({
                        GameEventType::Injury,
                        "Civilian injured"
                    });
                }
            }

            // Power outages ONLY for Electrician
            if (dynamic_cast<Electrician*>(&gs.activeUnit())) {
                if (t->getTerrain() == TerrainType::BUILDING &&
                    !t->hasPowerOutage() &&
                    std::rand() % 4 == 0) { // ~25%
                    t->setPowerOutage(true);
                    eventBus.publish({
                        GameEventType::PowerOutage,
                        "Power grid failure"
                    });
                }
            }
        }
    }

    // Count emergencies AFTER spawning
    int injuryCount = 0;
    int outageCount = 0;

    for (int y = 0; y < gs.map.getHeight(); ++y) {
        for (int x = 0; x < gs.map.getWidth(); ++x) {
            Tile* t = gs.map.getTile(x, y);
            if (!t) continue;

            if (t->hasInjured()) injuryCount++;
            if (t->hasPowerOutage()) outageCount++;
        }
    }

    // Loss conditions (role-independent)
    if (injuryCount >= 6) {
        eventBus.publish({
            GameEventType::GameLost,
            "City lost: too many injured civilians"
        });
        return;
    }

    if (outageCount >= 6) {
        eventBus.publish({
            GameEventType::GameLost,
            "City lost: infrastructure collapse"
        });
        return;
    }

    // Score penalties
    gs.score -= injuryCount;
    gs.score -= outageCount;

    // Advance turn
    gs.activeUnit().resetAP();
    gs.turn++;
    undoStack.clear();
    eventBus.publish({ GameEventType::TurnEnd, "Turn ended" });

    // Cleanup resolved incidents
    gs.incidents.erase(
        std::remove_if(
            gs.incidents.begin(),
            gs.incidents.end(),
            [](const std::unique_ptr<Incident>& inc) {
                return inc->isResolved();
            }
        ),
        gs.incidents.end()
    );

    // Fire-based win/loss
    int burningCount = 0;
    bool anyFireLeft = false;

    for (auto& inc : gs.incidents) {
        auto* fire = dynamic_cast<FireIncident*>(inc.get());
        if (!fire) continue;

        if (fire->isBurning()) burningCount++;
        if (!fire->isResolved()) anyFireLeft = true;
    }

    if (burningCount >= 8) {
        eventBus.publish({
            GameEventType::GameLost,
            "City lost: uncontrollable fires"
        });
        return;
    }

    if (!anyFireLeft && injuryCount == 0 && outageCount == 0) {
        eventBus.publish({
            GameEventType::GameWon,
            "City stabilized"
        });
        return;
    }
}

// event bus
EventBus& GameController::events() {
    return eventBus;
}
