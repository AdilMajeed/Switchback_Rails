#ifndef TRAINS_H
#define TRAINS_H

extern int trainId[50];
extern int trainRow[50];
extern int trainCol[50];
extern int trainDir[50];
extern int trainWait[50];
extern int targetR[50];
extern int targetC[50];
extern int nextRow[50];
extern int nextCol[50];
extern bool willMove[50];
extern bool trainRemoved[50];
extern bool trainCrashed[50];
extern bool active[50];
extern bool arrived[50];

extern int trainCount;

void printTrains();
void loadTrainsFromFile(); // called from io

// debug print
void printTrains();

// Called from io/sfml after level load to assign destinations
// void assignDestinationsToTrains();

// Move all trains using simple straight-line routing (PF student style)
// NOTE: this is a simple updater intended for early testing of movement.
// void moveAllTrainsSimple();

// ============================================================================
// TRAINS.H - Train logic
// ============================================================================
// ----------------------------------------------------------------------------
// TRAIN SPAWNING
// ----------------------------------------------------------------------------
// Spawn trains scheduled for the current tick.
void spawnTrainsForTick();

// ----------------------------------------------------------------------------
// TRAIN ROUTING
// ----------------------------------------------------------------------------
// Compute routes for all trains (Phase 2).
void determineAllRoutes();

// Compute next position/direction for a train.
bool determineNextPosition(int trainIndex, int &nr, int &nc);
// (Phase 2 functions - not implemented yet)
//bool determineNextPositionSimple(TrainSimple &t, int &nr, int &nc);

// Get next direction on entering a tile.
int getNextDirection(int trainIndex);

// Choose best direction at a crossing.
int getSmartDirectionAtCrossing(int r, int c, int dir, int trainId);

// ----------------------------------------------------------------------------
// TRAIN MOVEMENT
// ----------------------------------------------------------------------------
// Move trains and handle collisions (Phase 5).
void moveAllTrains();

// ----------------------------------------------------------------------------
// COLLISION DETECTION
// ----------------------------------------------------------------------------
// Detect trains targeting the same tile/swap/crossing.
void detectCollisions();

// ----------------------------------------------------------------------------
// ARRIVALS
// ----------------------------------------------------------------------------
// Mark trains that reached destinations.
void checkArrivals();

// ----------------------------------------------------------------------------
// EMERGENCY HALT
// ----------------------------------------------------------------------------
// Apply emergency halt in active zone.
void applyEmergencyHalt();

// Update emergency halt timer.
void updateEmergencyHalt();

#endif
