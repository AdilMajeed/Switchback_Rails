#include "switches.h"
#include "simulation_state.h"
#include "trains.h"
#include "grid.h"
#include "io.h"
#include <iostream>
using namespace std;

// ============================================================================
// SWITCHES.CPP - Switch management
// ============================================================================
int switchCount = 0;

char switchLetters[26];
int  switchModes[26];
int  switchStates[26];

int switchThresholdUp[26];
int switchThresholdRight[26];
int switchThresholdDown[26];
int switchThresholdLeft[26];

int switchCounterUp[26] = {0};
int switchCounterRight[26] = {0};
int switchCounterDown[26]  = {0};
int switchCounterLeft[26]  = {0};

string switchState0Labels[26];
string switchState1Labels[26];
string switchModeLabels[26];

int switchRows[26];
int switchColumns[26];
static int pendingFlip[26]; 

// helper func
int getSwitchArrayIndexFromLetter(char letter)
{
    if (letter >= 'A' && letter <= 'Z')
    {
        return letter - 'A';
    }
    else if (letter >= 'a' && letter <= 'z')
    {
        return letter - 'a';
    }
    else
    {
        return -1; // invalid hoga
    }
}

// UPDATE SWITCH COUNTERS
// Increment counters for trains entering switches.
void updateSwitchCounters()
{ //for every train currently on the grid check whether it is standing on a switch (A–Z). If yes then update that switch’s counters
    for (int trainIndex = 0; trainIndex < trainCount; trainIndex++){
        int row = trainRow[trainIndex]; //finding current coord of train
        int column = trainCol[trainIndex];
        char tile = grid[row][column]; //reading alphabets of tiles train is on

        if (tile >= 'A' && tile <= 'Z'){
            int switchIndex = getSwitchIndex(row, column);
            if (switchIndex < 0) continue; //invalid hogya-move to next train

            int direction = trainDir[trainIndex]; //find dir train comes from
            if (switchModes[switchIndex] == 1) //1 means global 
            {
                switchCounterUp[switchIndex]++;
                switchCounterRight[switchIndex]++;
                switchCounterDown[switchIndex]++;
                switchCounterLeft[switchIndex]++;
            }
            else
            {
                // PER_DIR mode -> increment only direction used
                if(direction == 0) 
                {switchCounterUp[switchIndex]++;
                }
                else if (direction == 1)
                { switchCounterRight[switchIndex]++;
                }
                else if (direction == 2) 
                {switchCounterDown[switchIndex]++;
                }
                else if (direction == 3) 
                {switchCounterLeft[switchIndex]++;
                }
            }

            if (DEBUG)
                cout << "[DEBUG] Switch " << switchLetters[switchIndex] << " counter UP/R/D/L = " << switchCounterUp[switchIndex] << "/" << switchCounterRight[switchIndex] << "/" << switchCounterDown[switchIndex] << "/" << switchCounterLeft[switchIndex] << "\n";
        }
    }
}

// QUEUE SWITCH FLIPS
// Queue flips when counters hit K.
void queueSwitchFlips(){ // basically it attempts to flip the switches after every 3 trains as K=3 in all files 
    for (int switchIndex = 0; switchIndex < switchCount; switchIndex++){
        // check PER_DIR abhee 
        if (switchModes[switchIndex] == 0){
            if (switchCounterUp[switchIndex] >= switchThresholdUp[switchIndex])
                pendingFlip[switchIndex] = 1;
            if (switchCounterRight[switchIndex] >= switchThresholdRight[switchIndex])
                pendingFlip[switchIndex] = 1;
            if (switchCounterDown[switchIndex] >= switchThresholdDown[switchIndex]) 
                pendingFlip[switchIndex] = 1;
            if (switchCounterLeft[switchIndex] >= switchThresholdLeft[switchIndex]) 
                pendingFlip[switchIndex] = 1;
        }
    }
}

// APPLY DEFERRED FLIPS
// Apply queued flips after movement.
void applyDeferredFlips(){ // attempts to turn the train after passing switches, 
    for (int switchIndex = 0; switchIndex < switchCount; switchIndex++){
        if (pendingFlip[switchIndex]){
            switchStates[switchIndex] = 1 - switchStates[switchIndex]; // toggle between 0 and 1, changes track config

            switchCounterUp[switchIndex] = 0;
            switchCounterRight[switchIndex] = 0;
            switchCounterDown[switchIndex] = 0;
            switchCounterLeft[switchIndex] = 0;

            pendingFlip[switchIndex] = 0;

            if (DEBUG)
                cout << "[DEBUG] SWITCH " << switchLetters[switchIndex] << " FLIPPED => now " << switchStates[switchIndex] << "\n";
        }
    }
}

// ----------------------------------------------------------------------------
// UPDATE SIGNAL LIGHTS
// ----------------------------------------------------------------------------
// Update signal colors for switches.
// ----------------------------------------------------------------------------
void updateSignalLights() {
}

// TOGGLE SWITCH STATE (Manual)
// Manually toggle a switch state.
void toggleSwitchState(int switchIndex){
    switchStates[switchIndex] = 1 - switchStates[switchIndex];
    if (DEBUG)
        cout << "[SWITCH] toggled " << switchStates[switchIndex] << " newState=" << switchStates[switchIndex] << " (" << (switchStates[switchIndex] ? switchState1Labels[switchIndex] : switchState0Labels[switchIndex])  << ")\n";
}

// GET SWITCH STATE FOR DIRECTION
// Return the state for a given direction.
int getSwitchStateForDirection(int switchIndex, int incomingDirection){
    int mode  = switchModes[switchIndex];
    int state = switchStates[switchIndex]; // 0 or 1

    if (DEBUG){
        cout << "[DEBUG] Switch " << switchLetters[switchIndex] << " incomingDirection=" << incomingDirection << " mode=" << mode << " state=" << state << "\n";
    }

    if (mode == 1){ // GLOBAL
        // GLOBAL mode ignores direction — always gives the same output
        return (state == 0 ? incomingDirection : (incomingDirection + 1) % 4);
    }

    if (state == 0){
        // STRAIGHT — continue in same direction
        return incomingDirection;
    }
    else{
        // TURN — rotate +1 clockwise
        return (incomingDirection + 1) % 4;
    }
}