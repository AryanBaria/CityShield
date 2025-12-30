#include "Map.h"
#include <iostream>

//Defualt constructor
Map::Map(int width, int height){
    //Set width and height
    this->width = width;
    this->height = height;

    //Set the array to the size of the height
    grid.reserve(height);

    //Loop for each row
    for (int y = 0; y < height; y++) {
        //Create a new array for the row
        std::vector<Tile> row;

        //Set the array to the size of the width
        row.reserve(width);

        //Loop for rows
        for (int x = 0; x < width; x++) {
            //Default to Road
            TerrainType terrain = TerrainType::ROAD;

            //simple terrain variety for now
            if (x == 4 && y == 4) terrain = TerrainType::WATER;
            if (x == 2 && y == 3) terrain = TerrainType::BUILDING;
            if (x == 1 && y == 1) terrain = TerrainType::PARK;
            if (x == 0 && y == 2) terrain = TerrainType::RUBBLE;

            //Add the tile to the grid
            row.emplace_back(x, y, terrain);
        }
        //Add the row
        grid.push_back(row);
    }
}

//Function to get a tile at position
Tile* Map::getTile(int x, int y) {
    //If not in bounds return null
    if (!isInBounds(x, y)) return nullptr;

    //Return the tile pointer
    return &grid[y][x];
}

//Function to check if position is in bounds
bool Map::isInBounds(int x, int y) const {
    //Check if position is valid
    return x >= 0 && y >= 0 && x < width && y < height;
}

//Function to get neighbors
std::vector<Tile*> Map::getNeighbors(int x, int y) {
    //Create an array for neighbors
    std::vector<Tile*> neighbors;

    //Array for directions
    int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};

    //Loop for the directions
    for (auto& d : dirs) {
        //get neighbor positions
        int nx = x + d[0];
        int ny = y + d[1];

        //Add if inbounds
        if (isInBounds(nx, ny)){
            neighbors.push_back(&grid[ny][nx]);
        }
    }
    //Return the neighbors
    return neighbors;
}

//Function to print the map (simple)
void Map::print() const {
    //Loop for height
    for (int y = 0; y < height; ++y) {
        //Loop for width
        for (int x = 0; x < width; ++x) {
            //Print the symbol
            std::cout << grid[y][x].getSymbol() << " ";
        }
        //New line for rows
        std::cout << "\n";
    }
}
