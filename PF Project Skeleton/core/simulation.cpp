#include "simulation.h"
#include "simulation_state.h"
#include "trains.h"
#include "switches.h"
#include "io.h"
#include <cstdlib>
#include <ctime>
#include "simulation.h"
#include "simulation_state.h"
#include "trains.h"
#include "switches.h"
#include "io.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

// #include <iostream>
using namespace std;

// ---------------------------------------------------------
// GLOBAL DATA (PF ONLY)
// ---------------------------------------------------------

// Train data stored in parallel arrays
int train_x[100];
int train_y[100];
int train_direction[100];
int train_state[100];
int train_delay[100];
int train_wait[100];
int train_prev_x[100];
int train_prev_y[100];

int trainCount = 0;
int trainsDelivered = 0;
int trainsCrashed = 0;
int totalWaitTicks = 0;
int totalSwitchFlips = 0;
int signalViolations = 0;
int energyUsed = 0;

int currentTick = 0;
int activeTrains = 0;

// Grid data
char grid[100][100];
int gridRows = 0;
int gridCols = 0;


// ---------------------------------------------------------
// PRINT GRID FUNCTION (PF STYLE — NO OOP)
// ---------------------------------------------------------
void printGrid() {
    cout << "\n=== Tick " << currentTick << " ===\n";

    for (int y = 0; y < gridRows; y++) {
        for (int x = 0; x < gridCols; x++) {

            bool trainHere = false;

            // Check trains
            for (int t = 0; t < trainCount; t++) {
                if (train_state[t] != 0 && train_state[t] != 3 && train_state[t] != 4) {
                    if (train_x[t] == x && train_y[t] == y) {
                        cout << (char)('0' + (t % 10));
                        trainHere = true;
                        break;
                    }
                }
            }

            if (!trainHere) {
                cout << grid[y][x];
            }
        }
        cout << "\n";
    }

    cout << "\nActive Trains:\n";
    for (int i = 0; i < trainCount; i++) {
        if (train_state[i] == 1 || train_state[i] == 2 || train_state[i] == 5) {
            cout << "  Train " << i 
                 << " at (" << train_x[i] << "," << train_y[i] << ") "
                 << "heading " << train_direction[i] << "\n";
        }
    }

    cout << "\nDelivered: " << trainsDelivered
         << " | Crashed: " << trainsCrashed << "\n";
}


// ---------------------------------------------------------
// INITIALIZE SIMULATION
// ---------------------------------------------------------
void initializeSimulation() {
    currentTick = 0;
    activeTrains = 0;

    for (int i = 0; i < trainCount; i++) {
        train_state[i] = 0;
        train_delay[i] = 0;
        train_wait[i] = 0;
        train_prev_x[i] = train_x[i];
        train_prev_y[i] = train_y[i];
    }

    trainsDelivered = 0;
    trainsCrashed = 0;
    totalWaitTicks = 0;
    totalSwitchFlips = 0;
    signalViolations = 0;
    energyUsed = 0;

    cout << "Simulation initialized (PF mode).\n";
}


// ---------------------------------------------------------
// TICK SIMULATION (PF STYLE STUBS)
// ---------------------------------------------------------
void simulateOneTick() {
    currentTick++;

    // PF: direct function calls (no OOP methods)
    // spawnTrains();
    // determineRoutes();
    // updateSwitches();
    // detectCollisions();
    // moveTrains();
    // updateSignals();

    printGrid();
}


// ---------------------------------------------------------
// CHECK IF DONE
// ---------------------------------------------------------
bool isSimulationComplete() {
    int completedTrains = 0;

    for (int i = 0; i < trainCount; i++) {
        if (train_state[i] == 3 || train_state[i] == 4) {
            completedTrains++;
        }
    }

    return (completedTrains == trainCount);
}