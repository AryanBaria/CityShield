#pragma once
#include "Map.h"

class Unit {
protected:
    //Instance Variables
    int x;
    int y;
    int AP;
    int maxAP;
    Map* map;

public:
    //Default constructor
    Unit(Map* m, int startX, int startY, int maxAP);

    //Destructor
    virtual ~Unit() {}

    //Getters
    int getX() const;
    int getY() const;
    int getAP() const;
    int getMaxAP() const;

    //Function to reset AP to max value
    void resetAP();

    //Function to make Undo easier
    void forceSet(int nx, int ny, int ap) { x = nx; y = ny; AP = ap; }

    //Function to move the unit
    virtual bool move(int dx, int dy);

    //Each unit will override this
    virtual bool specialAction() = 0;

    void addAP(int delta) { AP += delta; }

    void setPosNoCost(int nx, int ny) { x = nx; y = ny; }

};
