#include "simulation.h"
#include "simulation_state.h"
#include "trains.h"     // <--- Must be present
#include "switches.h"   // <--- Must be present
#include "grid.h"
#include "io.h"
#include <iostream>
using namespace std;
// ============================================================================
// HELPER: Print Grid to Terminal
// ============================================================================
void printGrid() {
    // 1. Requirement: Print Tick Number
    // Uses g_current_tick (snake_case) to match header
    cout << "Tick: " << g_current_tick << "\n";
    
    for (int r = 0; r < g_rows; ++r) {
        for (int c = 0; c < g_cols; ++c) {
            char display = g_grid[r][c];

            // 2. Overlay Trains
            for (int i = 0; i < MAX_TRAINS; ++i) {
                // Uses g_train_state, TRAIN_MOVING, g_train_x (snake_case)
                if (g_train_state[i] == TRAIN_MOVING && 
                    g_train_x[i] == c && g_train_y[i] == r) {
                    display = (char)('0' + (i % 10)); 
                    break; 
                }
            }
            cout << display;
        }
        cout << "\n";
    }
    cout << "--------------------------------------------------\n";
}

// ============================================================================
// SIMULATION FUNCTIONS
// ============================================================================

void initializeSimulation() {
    g_current_tick = 0;
}

bool isSimulationComplete() {
    if (g_numtrains == 0) return true;

    for (int i = 0; i < g_numtrains; ++i) {
        int s = g_train_state[i];
        // Check states: WAITING, MOVING, DELAYED, INACTIVE
        if (s == TRAIN_WAITING || s == TRAIN_MOVING || s == TRAIN_DELAYED || s == TRAIN_INACTIVE) {
            if (s == TRAIN_INACTIVE && g_train_spawntick[i] >= g_current_tick) {
                return false;
            }
            if (s != TRAIN_INACTIVE) return false;
        }
    }
    return true;
}

void simulateOneTick() {
    // 1. Spawn
    spawnTrains();

    // 2. Move
    moveTrains();

    // 3. Flip
    applySwitchFlips();

    // 4. Output
    printGrid();
    logTrainTrace();
    logSwitchState();
    
    // 5. Advance
    g_current_tick++;
}