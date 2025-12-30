#include "HealCommand.h"
#include "GameState.h"
#include "Tile.h"
#include "Medic.h"
#include "Unit.h"

bool HealCommand::execute(GameState& s) {
    auto& u = s.activeUnit();
    x = u.getX();
    y = u.getY();

    auto* m = dynamic_cast<Medic*>(&u);
    if (!m) return false;

    Tile* t = s.map.getTile(x, y);
    if (!t || !t->hasInjured()) return false;

    prevInjured = t->hasInjured();
    int beforeAP = u.getAP();

    bool ok = m->specialAction();
    if (!ok) return false;

    apSpent = beforeAP - u.getAP();
    s.score += 1;
    return true;
}

void HealCommand::undo(GameState& s) {
    auto& u = s.activeUnit();
    Tile* t = s.map.getTile(x, y);
    if (!t) return;

    t->setInjured(prevInjured);
    u.addAP(apSpent);
    s.score -= 1;
}
