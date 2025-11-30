#ifndef GRID_H
#define GRID_H

// Direction offsets for movement (up, right, down, left)
extern int rowDirection[4];
extern int colDirection[4];

// Grid representation for visualization
extern int tileGrid[100][100];

// ============================================================================
// GRID.H - Grid manipulation functions
// ============================================================================
// Functions for working with the 2D grid map.
// ============================================================================

// Print the tile grid for debugging purposes
void printTileGrid();

// Check if a position is within grid bounds
bool isInBounds(int row, int col);

// Check if a tile is track that trains can move on
bool isTrackTile(char tileType);

// Check if a tile is a switch (A-Z)
bool isSwitchTile(char tile);

// Get the switch index from grid position
int getSwitchIndex(int row, int col);

// Check if a tile is a train spawn point
bool isSpawnPoint(char tile, int row, int col);

// Check if a position is a valid destination point
bool isDestinationPoint(int row, int col);

// Toggle safety tile at position (for mouse editing)
void toggleSafetyTile();

// Check if movement in given direction is valid
bool okMove(int currentRow, int currentCol, int direction);

#endif