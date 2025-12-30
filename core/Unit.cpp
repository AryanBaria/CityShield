#include "Unit.h"

//Default constructor
Unit::Unit(Map* m, int startX, int startY, int maxAP){
    //Set values
    this->map = m;
    this->x = startX;
    this->y = startY;
    this->AP = maxAP;
    this->maxAP = maxAP;
}

//Getter for x
int Unit::getX() const{
     return x; 
}

//Getter for y
int Unit::getY() const{
    return y;
}

//Getter for AP
int Unit::getAP() const{
    return AP;
}

//Getter for maxAP
int Unit::getMaxAP() const{
    return maxAP;
}

//Function to reset AP to max value
void Unit::resetAP(){ 
    //Set AP to maxAP
    AP = maxAP; 
}

//Function to move the unit
bool Unit::move(int dx, int dy) {
    //Set the new position
    int newX = x + dx;
    int newY = y + dy;

    //Get the tile moved to 
    Tile* next = map->getTile(newX, newY);

    //If not a real tile dont move
    if (!next || !next->isWalkable()) return false;

    //Get the cost to move 
    int cost = next->getMoveCost();

    //If cost is more than AP dont move
    if (AP < cost) return false;

    //Set the new values and move
    AP -= cost;
    x = newX;
    y = newY;
    return true;
}
