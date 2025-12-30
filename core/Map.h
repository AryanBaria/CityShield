#ifndef MAP_H
#define MAP_H

#include <vector>
#include "Tile.h"

class Map {
private:
    //Instance variables
    int width;
    int height;

    //2D array for grid
    std::vector<std::vector<Tile>> grid;

public:
    //Defualt constructor
    Map(int width = 15, int height = 15);

    //Function to get a tile at position
    Tile* getTile(int x, int y);

    //Function to check if position is in bounds
    bool isInBounds(int x, int y) const;

    //Get an array of the neighboring tiles of the position
    std::vector<Tile*> getNeighbors(int x, int y);

    //Function to print the grid
    void print() const;

    int getWidth() const { return width; }
    int getHeight() const { return height; }

};

#endif
