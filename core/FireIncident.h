#pragma once
#include "Incident.h"

class FireIncident : public Incident {
public:
    FireIncident(int x, int y);

    void onTurnEnd(GameState& state) override;
    bool resolve(Unit& unit, GameState& state) override;

    bool isBurning() const;
    bool isResolved() const override;

    int getX() const { return x; }
    int getY() const { return y; }

private:
    int x;
    int y;

    int intensity = 1;     // 1 = smolder, 2 = burning
    int turnsAlive = 0;    // how long this fire has existed
};
