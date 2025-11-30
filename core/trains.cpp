#include "trains.h"
#include "simulation_state.h"
#include "grid.h"
#include "switches.h"
#include <cstdlib>
#include <iostream>

using namespace std;

int trainId[50];
int trainRow[50];
int trainCol[50];
int trainDir[50];
int trainWait[50];
int targetR[50];
int targetC[50];
int nextRow[50];
int nextCol[50];
bool willMove[50];
bool trainRemoved[50];
bool trainCrashed[50];
bool active[50];
bool arrived[50];
int trainCount = 0;

void printTrains(){
    if (DEBUG){
        cout << "TRAINS LOADED:\n";
        for (int i = 0; i < trainCount; i++){
            cout << "Train " << trainId[i] << " at (" << trainRow[i] << "," << trainCol[i] << ")" << " dir=" << trainDir[i] << " wait=" << trainWait[i] << endl;
        }
    }
}

void loadTrainsFromFile()
{
    // this will be filled by io.cpp
}

// ============================================================================
// TRAINS.CPP - Train logic
// ============================================================================

// Storage for planned moves (for collisions).

// Previous positions (to detect switch entry).

// ----------------------------------------------------------------------------
// SPAWN TRAINS FOR CURRENT TICK
// ----------------------------------------------------------------------------
// Activate trains scheduled for this tick.
// ----------------------------------------------------------------------------
void spawnTrainsForTick() // no need as its been done in simulation file 
{
}

// ----------------------------------------------------------------------------
// DETERMINE NEXT POSITION for a train
// ----------------------------------------------------------------------------
// Compute next position/direction from current tile and rules.
// ----------------------------------------------------------------------------
bool determineNextPosition(int trainIndex, int &nextRow, int &nextCol){
    // PDF direction mapping: 0=up, 1=right, 2=down, 3=left
    const int deltaRow[4] = {-1, 0, 1, 0};
    const int deltaCol[4] = {0, 1, 0, -1};

    // waiting (spawn delay)
    if (trainWait[trainIndex] > 0){
        totalWaitTime++;
        trainWait[trainIndex]--;
        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " waiting. wait now=" << trainWait[trainIndex] << "\n";
        return false;
    }

    // if already at destination tile
    if (isDestinationPoint(trainRow[trainIndex], trainCol[trainIndex])){
        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " already arrived.\n";
        return false;
    }

    // candidate cell straight ahead
    int candRow = trainRow[trainIndex] + deltaRow[trainDir[trainIndex]];
    int candCol = trainCol[trainIndex] + deltaCol[trainDir[trainIndex]];

    // bounds
    if (candRow < 0 || candRow >= ROWS || candCol < 0 || candCol >= COLS){
        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " -> Out of bounds trying (" << candRow << "," << candCol << ")\n";
        return false;
    }

    char tile = grid[candRow][candCol];
    if (DEBUG)
        cout << "[DEBUG] Train " << trainId[trainIndex] << " wants to move from (" << trainRow[trainIndex] << "," << trainCol[trainIndex] << ") -> (" << candRow << "," << candCol << ") tile='" << tile << "' dir=" << trainDir[trainIndex] << "\n";

    // allowed chars on track
    bool passable = (tile == '=') || (tile == '|') || (tile == '/') || (tile == '\\') || (tile == '+') || (tile == 'S') || (tile == 'D') || (tile >= 'A' && tile <= 'Z');

    if (!passable){
        trainCrashed[trainIndex] = true;
        trainsCrashed++;
        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " CRASHED: no track at (" << candRow << "," << candCol << ")\n";
        return false;
    }

    // If the next tile is '=' require horizontal approach (right or left)
    if (tile == '=' && !(trainDir[trainIndex] == 1 || trainDir[trainIndex] == 3)){
        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " BLOCKED: wrong approach to '='\n";
        return false;
    }
    // If the next tile is '|' require vertical approach (up or down)
    if (tile == '|' && !(trainDir[trainIndex] == 0 || trainDir[trainIndex] == 2)){
        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " BLOCKED: wrong approach to '|'\n";
        return false;
    }

    // curves: update trainDir[trainIndex] **before** moving, so the train exits the cell with the new dir next tick
    if (tile == '/'){
        // '/' mapping: up->right, right->up, down->left, left->down
        if (trainDir[trainIndex] == 0)
            trainDir[trainIndex] = 1;
        else if (trainDir[trainIndex] == 1)
            trainDir[trainIndex] = 0;
        else if (trainDir[trainIndex] == 2)
            trainDir[trainIndex] = 3;
        else if (trainDir[trainIndex] == 3)
            trainDir[trainIndex] = 2;

        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " turns at '/' -> new dir=" << trainDir[trainIndex] << "\n";
    }
    else if (tile == '\\'){
        // '\' mapping: up->left, left->up, down->right, right->down
        if (trainDir[trainIndex] == 0)
            trainDir[trainIndex] = 3;
        else if (trainDir[trainIndex] == 3)
            trainDir[trainIndex] = 0;
        else if (trainDir[trainIndex] == 2)
            trainDir[trainIndex] = 1;
        else if (trainDir[trainIndex] == 1)
            trainDir[trainIndex] = 2;

        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " turns at '\\' -> new dir=" << trainDir[trainIndex] << "\n";
    }
    else if (tile == '+'){
        // to be done
        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " crossing '+' straight.\n";
    }
    else if (isalpha(tile)){ // SWITCH TILE
        // ignore S and D (start / destination)
        if (tile != 'S' && tile != 'D'){
            int switchIndex = getSwitchIndex(candRow, candCol);
            int incoming = trainDir[trainIndex];

            if (switchIndex >= 0){
                // update exactly one counter
                switch (incoming){
                case 0:
                    switchCounterUp[switchIndex]++;
                    break;
                case 1:
                    switchCounterRight[switchIndex]++;
                    break;
                case 2:
                    switchCounterDown[switchIndex]++;
                    break;
                case 3:
                    switchCounterLeft[switchIndex]++;
                    break;
                }

                if (DEBUG)
                    cout << "[DEBUG] Switch " << switchLetters[switchIndex] << " counter UP/R/D/L = " << switchCounterUp[switchIndex] << "/" << switchCounterRight[switchIndex] << "/" << switchCounterDown[switchIndex] << "/" << switchCounterLeft[switchIndex] << "\n";

                // chk flip cond
                bool shouldFlip = (incoming == 0 && switchCounterUp[switchIndex] == switchThresholdUp[switchIndex]) || (incoming == 1 && switchCounterRight[switchIndex] == switchThresholdRight[switchIndex]) || (incoming == 2 && switchCounterDown[switchIndex] == switchThresholdDown[switchIndex]) || (incoming == 3 && switchCounterLeft[switchIndex] == switchThresholdLeft[switchIndex]);

                if (shouldFlip){
                    switchStates[switchIndex] ^= 1; // flips using XOR
                    totalSwitchFlips++;
                    switchCounterUp[switchIndex] = switchCounterRight[switchIndex] = switchCounterDown[switchIndex] = switchCounterLeft[switchIndex] = 0;

                    if (DEBUG)
                        cout << "[DEBUG] SWITCH " << switchLetters[switchIndex] << " FLIPPED => now " << (switchStates[switchIndex] ? switchState1Labels[switchIndex] : switchState0Labels[switchIndex]) << "\n";
                }

                // change dir based on switch state
                int newDir = getSwitchStateForDirection(switchIndex, trainDir[trainIndex]);

                if (DEBUG)
                    cout << "[DEBUG] Switch decided new direction = " << newDir << "\n";

                trainDir[trainIndex] = newDir;
            }
        }
    }

    // Train needs to be removed when it reaches D (destination)
    if (tile == 'D' && isDestinationPoint(candRow, candCol)){
        if (DEBUG)
            cout << "[DEBUG] Train " << trainId[trainIndex] << " REACHED DESTINATION at (" << candRow << "," << candCol << ")" << " and will be REMOVED.\n";
        rainCounter = 0;
        trainRemoved[trainIndex] = true;
        trainsReached++;
        return true;
    }
    nextRow = candRow;
    nextCol = candCol;

    // WEATHER EFFECTS
    if (WEATHER == "RAIN"){
        rainCounter++;

        // After every 'rainDelayAfter' moves, train must wait 1 tick
        if (rainCounter % rainDelayAfter == 0){
            trainWait[trainIndex] = 1; // force 1 tick delay
            if (DEBUG)
                cout << "[DEBUG] WEATHER RAIN applied slowdown to Train " << trainId[trainIndex] << " at (" << trainRow[trainIndex] << "," << trainCol[trainIndex] << ")\n";
        }
    }

    return true;
}

// ----------------------------------------------------------------------------
// GET NEXT DIRECTION based on current tile and direction
// ----------------------------------------------------------------------------
// Return new direction after entering the tile.
// ----------------------------------------------------------------------------
int getNextDirection()
{
    return 0;
}

// ----------------------------------------------------------------------------
// SMART ROUTING AT CROSSING - Route train to its matched destination
// ----------------------------------------------------------------------------
// Choose best direction at '+' toward destination.
// ----------------------------------------------------------------------------
// int getSmartDirectionAtCrossing(int r, int c, int dir, int trainId)
int getSmartDirectionAtCrossing(int dir)
{ // to be done
    return dir;
}

// ----------------------------------------------------------------------------
// DETERMINE ALL ROUTES (PHASE 2)
// ----------------------------------------------------------------------------
// Fill next positions/directions for all trains.
// ----------------------------------------------------------------------------
void determineAllRoutes()
{
}

// ----------------------------------------------------------------------------
// MOVE ALL TRAINS (PHASE 5)
// ----------------------------------------------------------------------------
// Move trains; resolve collisions and apply effects.
// ----------------------------------------------------------------------------
void moveAllTrains(){ 
    for (int i = 0; i < trainCount; i++){
        int nextRow, nextCol;

        // Try to get next position
        if (trainRemoved[i] || trainCrashed[i])
            continue;
        bool ok = determineNextPosition(i, nextRow, nextCol);

        if (ok){
            // Update train position
            trainRow[i] = nextRow;
            trainCol[i] = nextCol;
        }
        else{
            // For debugging
            cout << "Train " << trainId[i] << " cannot move from (" << trainRow[i] << "," << trainCol[i] << ") dir=" << trainDir[i] << endl;
        }
    }
}

// ----------------------------------------------------------------------------
// DETECT COLLISIONS WITH PRIORITY SYSTEM
// ----------------------------------------------------------------------------
// Resolve same-tile, swap, and crossing conflicts.
// ----------------------------------------------------------------------------
void detectCollisions()
{
}

// ----------------------------------------------------------------------------
// CHECK ARRIVALS
// ----------------------------------------------------------------------------
// Mark trains that reached destinations.
// ----------------------------------------------------------------------------
void checkArrivals()
{
}

// ----------------------------------------------------------------------------
// APPLY EMERGENCY HALT
// ----------------------------------------------------------------------------
// Apply halt to trains in the active zone.
// ----------------------------------------------------------------------------
void applyEmergencyHalt()
{
}

// ----------------------------------------------------------------------------
// UPDATE EMERGENCY HALT
// ----------------------------------------------------------------------------
// Decrement timer and disable when done.
// ----------------------------------------------------------------------------
void updateEmergencyHalt()
{
}