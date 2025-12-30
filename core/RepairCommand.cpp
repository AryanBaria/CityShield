#include "RepairCommand.h"
#include "GameState.h"
#include "Tile.h"
#include "Electrician.h"
#include "Unit.h"

bool RepairCommand::execute(GameState& s) {
    auto& u = s.activeUnit();
    x = u.getX();
    y = u.getY();

    auto* e = dynamic_cast<Electrician*>(&u);
    if (!e) return false;

    Tile* t = s.map.getTile(x, y);
    if (!t || !t->hasPowerOutage()) return false;

    prevOutage = t->hasPowerOutage();
    int beforeAP = u.getAP();

    bool ok = e->specialAction();
    if (!ok) return false;

    apSpent = beforeAP - u.getAP();
    s.score += 2;
    return true;
}

void RepairCommand::undo(GameState& s) {
    auto& u = s.activeUnit();
    Tile* t = s.map.getTile(x, y);
    if (!t) return;

    t->setPowerOutage(prevOutage);
    u.addAP(apSpent);
    s.score -= 2;
}
