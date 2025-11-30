#ifndef SWITCHES_H
#define SWITCHES_H

#include <string>
using namespace std;

#define SWITCH_MODE_PER_DIR  0
#define SWITCH_MODE_GLOBAL   1

// ============================================================================
// SWITCHES.H - Switch logic
// ============================================================================
extern int switchCount;
extern char switchLetters[26];

// MODE: 0 = PER_DIR, 1 = GLOBAL
extern int switchModes[26];
extern string switchModeLabels[26];

// INITIAL STATE (0 or 1)
extern int switchStates[26];

// DIRECTION-BASED K VALUES
extern int switchThresholdUp[26];
extern int switchThresholdRight[26];
extern int switchThresholdDown[26];
extern int switchThresholdLeft[26];

// COUNTERS THAT INCREMENT AS TRAINS PASS
extern int switchCounterUp[26];
extern int switchCounterRight[26];
extern int switchCounterDown[26];
extern int switchCounterLeft[26];

// HUMAN LABELS FOR STATE 0 AND STATE 1
extern string switchState0Labels[26];
extern string switchState1Labels[26];

// SWITCH COORDINATES ON GRID
extern int switchRows[26];
extern int switchColumns[26];

int getSwitchArrayIndexFromLetter(char letter);
int findSwitchIndex(char letter);

// ----------------------------------------------------------------------------
// SWITCH COUNTER UPDATE
// ----------------------------------------------------------------------------
// Increment counters when trains enter switches.
void updateSwitchCounters();

// ----------------------------------------------------------------------------
// FLIP QUEUE
// ----------------------------------------------------------------------------
// Queue flips when counters reach K.
void queueSwitchFlips();

// ----------------------------------------------------------------------------
// DEFERRED FLIP
// ----------------------------------------------------------------------------
// Apply queued flips after movement.
void applyDeferredFlips();

// ----------------------------------------------------------------------------
// SIGNAL CALCULATION
// ----------------------------------------------------------------------------
// Update switch signal colors.
void updateSignalLights();

// ----------------------------------------------------------------------------
// SWITCH TOGGLE (for manual control / editing)
// ----------------------------------------------------------------------------
// Manually toggle a switch state.
void toggleSwitchState(int switchIndex);

// ----------------------------------------------------------------------------
// HELPER FUNCTIONS
// ----------------------------------------------------------------------------
// Get state for a given direction.
int getSwitchStateForDirection(int switchIndex, int incomingDirection);

int getSwitchIndex(int row, int column);
#endif