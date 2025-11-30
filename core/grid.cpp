#include "switches.h"
#include "grid.h"
#include "simulation_state.h"
#include <iostream>
using namespace std;

// Array to handle grid visualization
int tileGrid[100][100];

// Arrays to handle direction offsets (up, right, down, left)
int rowDirection[4] = {-1, 0, 1, 0};
int colDirection[4] = {0, 1, 0, -1};

// ============================================================================
// GRID.CPP - Grid utilities
// ============================================================================

// Check if a position is inside the grid boundaries
bool isInBounds(int row, int col)
{
    if(row >= 0 && row < ROWS && col >= 0 && col < COLS)
        return true;
    else
        return false;
}
// Check if a tile can be traversed by trains
bool isTrackTile(char tileType) 
{
    if (tileType == '=' || tileType == '|' || tileType == '+' || tileType == '/' || tileType == '\\')
    {
        return true;
    } 
    return false;
}

// Check if a tile represents a switch
bool isSwitchTile(char tile)
{
    if (tile >= 'A' && tile <= 'Z')
    {
        return true;
    }
    else 
    {
        return false;
    }
}

// Get switch index from grid position
int getSwitchIndex(int row, int col)
{
    for (int switchIndex = 0; switchIndex < switchCount; switchIndex++)
    {
        if (switchRows[switchIndex] == row && switchColumns[switchIndex] == col)
        {
            return switchIndex;
        }
    }
    return -1;
}


// Check if a tile is a train spawn point
bool isSpawnPoint(char tile)
{
    if (tile == 'S')
    {
        return true;
    }
    else 
    {
        return false;
    } 
}
// Check if a position is a valid destination point

bool isDestinationPoint(int row, int col)
{
    
    if (grid[row][col] != 'D') //using char grid[100][100] made in simulationstate
       { 
       return false; //eliminate other possibilities beforehand
        }
    // If it's "=D=" pattern, that's a switch, not a destination 
    if (col > 0 && col < (COLS - 1) && grid[row][col - 1] == '=' && grid[row][col + 1] == '=') 
    { 
    // (col > 0 && col < (COLS - 1) helps in staying IN BOUNDS
    //Tile to the left is '=' tells Tile to the RHS is '='
        return false;   // cuz this D is part of a switch
    }
    // Otherwise, treat it as valid destination- only D possible here
    return true;
}


// Toggle a safety tile (placeholder implementation)
void toggleSafetyTile(){
    // Implementation pending
}

// Convert character map to numerical tile representation
void convertCharMapToTiles(){
    // for (int row = 0; row < ROWS; row++){
    //     for (int col = 0; col < COLS; col++){
    //         char gridCharacter = grid[row][col];

    //         if (gridCharacter == 'S')
    //             tileGrid[row][col] = 4; // spawn point
    //         else if (gridCharacter == 'D')
    //             tileGrid[row][col] = 5; // destination
    //         else if (gridCharacter == '=')
    //             tileGrid[row][col] = 1; // horizontal track
    //         else if (gridCharacter == '|')
    //             tileGrid[row][col] = 2; // vertical track
    //         else if (gridCharacter >= 'A' && gridCharacter <= 'Z')
    //             tileGrid[row][col] = 6; // switch
    //         else
    //             tileGrid[row][col] = 0; // empty space
    //     }
    // }
}

// Print the tile grid for debugging purposes
void printTileGrid()
{
    if (DEBUG)
    {
        for (int row = 0; row < ROWS; row++)
        {
            for (int col = 0; col < COLS; col++)
            {
                cout << tileGrid[row][col];
            }
            cout << endl; 
        }
    }
}
// Get the tile type at specified position
int whatTile(int row, int col)
{
    if (!isInBounds(row, col))
        return 0;
    return tileGrid[row][col];
}
// Check if a move in given direction is valid
bool okMove(int currentRow, int currentCol, int direction)
{
    int nextRow = currentRow + rowDirection[direction]; //calc next move
    int nextCol = currentCol + colDirection[direction]; //all in simulationstate

    if (!isInBounds(nextRow, nextCol))
        return false;

    char targetTile = grid[nextRow][nextCol]; //storing in targeTile for ez check

    // Check if target tile is traversable
    if (targetTile == '=' || targetTile == '|' || targetTile == '/' || targetTile == '\\' || targetTile == 'S' || targetTile == 'D' || targetTile == '+' || (targetTile >= 'A' && targetTile <= 'Z'))    { // check if switches-still traversable
        return true; 
    }

    return false;
}
