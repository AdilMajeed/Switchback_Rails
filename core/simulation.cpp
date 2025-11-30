#include "simulation.h"
#include "simulation_state.h"
#include "trains.h"
#include "switches.h"
#include "io.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
using namespace std;

// ============================================================================
// SIMULATION.CPP - Implementation of main simulation logic
// ============================================================================

// ----------------------------------------------------------------------------
// INITIALIZE SIMULATION
// ----------------------------------------------------------------------------


void initializeSimulation(){
    initializeLogFiles();
    cout << "\n=== STARTING SIMPLE SIMULATION ===\n";

    while (!isSimulationComplete()){
        simulateOneTick();
        logSwitchState();
        logSignalState();
    }

    writeMetrics();        
    cout << "\n=== SIMULATION ENDED ===\n";
}

// SIMULATE ONE TICK
void simulateOneTick(){
    if(DEBUG){
        cout << "\n = Train Count: " << trainCount << " === \n";
        cout << "\n=== TICK " << currentTick << " ===\n";
    }


    for (int i = 0; i < trainCount; i++){
        if (DEBUG){
            cout << "[DEBUG] Train " << trainId[i] << " START at (" << trainRow[i] << "," << trainCol[i] << "), dir=" << trainDir[i] << "\n";
        }

        int nextRow = 0;
        int nextCol = 0;
        if(trainRemoved[i] || trainCrashed[i]) continue;
        bool ok = determineNextPosition(i, nextRow, nextCol);

        if (DEBUG){
            cout << "[DEBUG] determineNextPosition returned: " << (ok ? "true" : "false") << "\n";
        }

        if (ok){
            if (DEBUG){
                cout << "[DEBUG] MOVING Train " << trainId[i]
                    << " to (" << nextRow+1 << "," << nextCol << ")\n";
            }
            trainRow[i] = nextRow;
            trainCol[i] = nextCol;
        }
        else{
            if (DEBUG){
                cout << "[DEBUG] Train " << trainId[i] << " BLOCKED - staying at (" << trainRow[i] << "," << trainCol[i] << ")\n";
            }
        }
    }
    logTrainTrace();  // io
    updateSwitchCounters();  // switches
    queueSwitchFlips();     // switches
    applyDeferredFlips();    // switches
    totalTicks++;
    currentTick++;
    printTerminalState(); // io
}

// CHECK IF SIMULATION IS COMPLETE
bool isSimulationComplete(){
    if (currentTick >= 100) // avoid infinite loops
        return true;

    int active = 0; // Count active trains - the ones that arent removed + not crashed)
    for (int i = 0; i < trainCount; i++){
        if (!trainRemoved[i] && !trainCrashed[i])
            active++;
    }
    return active == 0; 
}
