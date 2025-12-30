#include "Tile.h"

//Defualt constructor
Tile::Tile(int x, int y, TerrainType terrain){
    //Set values
    this->x = x;
    this->y = y;
    this->terrain = terrain;
    this->fireState = FireState::SAFE;
    this->blocked = false;
    powerOutage = false;
    injured = false;
}

//Getter for x position
int Tile::getX() const{ 
    return x; 
}

//Getter for y position
int Tile::getY() const{ 
    return y; 
}

//Getter for TerrainType
TerrainType Tile::getTerrain() const{ 
    return terrain;
}

//Getter for FireState
FireState Tile::getFireState() const{
    return fireState; 
}

//Setter for FireState 
void Tile::setFireState(FireState s) { fireState = s; }

//Setter for blocked
void Tile::setBlocked(bool value) {
    blocked = value;
}

bool Tile::hasPowerOutage() const {
    return powerOutage;
}

void Tile::setPowerOutage(bool value) {
    powerOutage = value;
}

bool Tile::hasInjured() const {
    return injured;
}

void Tile::setInjured(bool value) {
    injured = value;
}


//Function to check if tile is traversable 
bool Tile::isWalkable() const {
    //Check if the tile is not water or not blocked
    return terrain != TerrainType::WATER && !blocked;
}

//Function to get the AP for the tile
int Tile::getMoveCost() const {
    //Switch and return based on TerrainType
    switch (terrain) {
        case TerrainType::ROAD: return 1;
        case TerrainType::PARK: return 2;
        case TerrainType::BUILDING: return 2;
        case TerrainType::RUBBLE: return 3;
        case TerrainType::WATER: return -1;
    }

    //Error so unpassable
    return -1;
}

//Function to get the symbol for printing
std::string Tile::getSymbol() const {
    //Set symbol based on FireState
    if (fireState == FireState::BURNING) return "Burn";
    if (fireState == FireState::SMOLDERING) return "Smol";

    //If no fire, set based on TerrainType
    switch (terrain) {
        case TerrainType::ROAD: return ".";
        case TerrainType::PARK: return "Park";
        case TerrainType::BUILDING: return "Bldg";
        case TerrainType::RUBBLE: return "Rub";
        case TerrainType::WATER: return "~";
    }

    //Error symbol
    return "?";
}
