#pragma once

class GameState;   // forward declaration
class Unit;        // forward declaration

class Incident {
public:
    virtual ~Incident() = default;

    virtual void onTurnEnd(GameState& state) = 0;
    virtual bool resolve(Unit& unit, GameState& state) = 0;
    virtual bool isResolved() const = 0;
};
