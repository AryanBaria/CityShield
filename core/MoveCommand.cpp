#include "MoveCommand.h"
#include "GameState.h"
#include "Tile.h"
#include "Unit.h"

bool MoveCommand::execute(GameState& s) {
    auto& u = s.activeUnit();
    int nx = u.getX() + dx;
    int ny = u.getY() + dy;

    Tile* t = s.map.getTile(nx, ny);
    if (!t || !t->isWalkable()) return false;

    int cost = t->getMoveCost();
    if (cost < 0 || u.getAP() < cost) return false;

    prevX = u.getX();
    prevY = u.getY();
    apSpent = cost;

    return u.move(dx, dy);
}

void MoveCommand::undo(GameState& s) {
    auto& u = s.activeUnit();
    // requires helpers in Unit.h (see below)
    u.addAP(apSpent);
    u.setPosNoCost(prevX, prevY);
}
