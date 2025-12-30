#include "ExtinguishCommand.h"
#include "GameState.h"
#include "Tile.h"
#include "Firefighter.h"
#include "Unit.h"

static int encode(FireState fs){
    switch(fs){ case FireState::SAFE: return 0; case FireState::SMOLDERING: return 1; case FireState::BURNING: return 2; }
    return 0;
}
static FireState decode(int v){
    if(v==2) return FireState::BURNING;
    if(v==1) return FireState::SMOLDERING;
    return FireState::SAFE;
}

bool ExtinguishCommand::execute(GameState& s) {
    auto& u = s.activeUnit();
    x = u.getX(); y = u.getY();

    auto* ff = dynamic_cast<Firefighter*>(&u);
    if (!ff) return false;

    Tile* t = s.map.getTile(x,y);
    if (!t) return false;

    prevState = encode(t->getFireState());
    int beforeAP = u.getAP();

    bool ok = ff->specialAction();
    if (!ok) return false;

    apSpent = beforeAP - u.getAP();
    if (prevState == 2) s.score += 1; // BURNING -> SMOLDERING
    else if (prevState == 1) s.score += 2; // SMOLDERING -> SAFE
    return true;
}

void ExtinguishCommand::undo(GameState& s) {
    auto& u = s.activeUnit();
    Tile* t = s.map.getTile(x,y);
    if (!t) return;

    t->setFireState( decode(prevState) );
    u.addAP(apSpent);

    if (prevState == 2) s.score -= 1;
    else if (prevState == 1) s.score -= 2;
}
