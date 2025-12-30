#ifndef TILE_H
#define TILE_H

#include <string>

//enum for the type of tile
enum class TerrainType {
    //Different types of tiles
    ROAD,
    PARK,
    BUILDING,
    RUBBLE,
    WATER
};

//enum for the state of the fire
enum class FireState {
    //Different types of states
    SAFE,
    SMOLDERING,
    BURNING
};

class Tile {
private:
    //Instance variables
    int x;
    int y;
    TerrainType terrain;
    FireState fireState;
    bool powerOutage;
    bool injured;
    bool blocked;

public:
    //Defualt constructor
    Tile(int x, int y, TerrainType terrain);

    //Getters
    int getX() const;
    int getY() const;
    TerrainType getTerrain() const;
    FireState getFireState() const;

    //Setters
    void setFireState(FireState s);
    void setBlocked(bool value);

    //Function to check if tile is traversable 
    bool isWalkable() const;
    
    //Function to get the AP for the tile
    int getMoveCost() const;

    // Electrician-related
    bool hasPowerOutage() const;
    void setPowerOutage(bool value);

    // Medic-related
    bool hasInjured() const;
    void setInjured(bool value);

    //For console display
    std::string getSymbol() const;
};

#endif