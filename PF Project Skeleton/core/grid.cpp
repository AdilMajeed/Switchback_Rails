#include "grid.h"
#include "simulation_state.h"
#include "grid.h"
#include "simulation_state.h"

// Global grid and data stored as simple arrays
int gridRows;
int gridCols;
char grid[MAX_ROWS][MAX_COLS];

int spawnCount;
int spawnPointsX[MAX_SPAWNS];
int spawnPointsY[MAX_SPAWNS];

int destCount;
int destPointsX[MAX_DESTS];
int destPointsY[MAX_DESTS];

// --------------------------------------------------
// Check bounds
// --------------------------------------------------
bool isInBounds(int x, int y) {
    return x >= 0 && x < gridCols && y >= 0 && y < gridRows;
}

// --------------------------------------------------
// Track tile checking
// --------------------------------------------------
bool isTrackTile(char tile) {
    if (tile == '-' || tile == '|' || tile == '/' || tile == '\\' ||
        tile == '+' || tile == '=' || tile == 'S' || tile == 'D')
        return true;

    // A–Z
    return (tile >= 'A' && tile <= 'Z');
}

// --------------------------------------------------
// Switch tile check
// --------------------------------------------------
bool isSwitchTile(char tile) {
    return (tile >= 'A' && tile <= 'Z');
}

// --------------------------------------------------
// Convert switch char → index
// --------------------------------------------------
int getSwitchIndex(char tile) {
    if (tile >= 'A' && tile <= 'Z') {
        return tile - 'A';
    }
    return -1;
}

// --------------------------------------------------
// Spawn point check
// --------------------------------------------------
bool isSpawnPoint(int x, int y) {
    for (int i = 0; i < spawnCount; i++) {
        if (spawnPointsX[i] == x && spawnPointsY[i] == y) {
            return true;
        }
    }
    return false;
}

// --------------------------------------------------
// Destination point check
// --------------------------------------------------
bool isDestinationPoint(int x, int y) {
    for (int i = 0; < destCount; i++) {
        if (destPointsX[i] == x && destPointsY[i] == y) {
            return true;
        }
    }
    return false;
}

// --------------------------------------------------
// Toggle safety tile
// --------------------------------------------------
bool toggleSafetyTile(int x, int y) {
    if (!isInBounds(x, y)) return false;

    if (grid[y][x] == '=') {
        grid[y][x] = '-'; // Default horizontal
        return true;
    }

    if (grid[y][x] == '-' || grid[y][x] == '|') {
        grid[y][x] = '=';
        return true;
    }

    return false;
}