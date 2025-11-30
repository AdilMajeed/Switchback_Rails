#include "app.h"
#include "../core/simulation_state.h"
#include "../core/simulation.h"
#include "../core/io.h"
#include <iostream>
#include "../core/grid.h"
#include "../core/trains.h"
#include <string>
using namespace std;

// ============================================================================
// MAIN.CPP - Entry point of the application (NO CLASSES)
// ============================================================================

// ----------------------------------------------------------------------------
// MAIN ENTRY POINT
// ----------------------------------------------------------------------------
// This function is the main entry point of the application. It handles command
// line arguments to specify the level file to load, loads the level file using
// loadLevelFile, initializes the simulation system, initializes the SFML
// application window, prints control instructions to the console, runs the
// main application loop, cleans up resources, and prints final simulation
// statistics. Returns 0 on success, 1 on error (e.g., failed to load level
// file or initialize application).
// ----------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    // Default level file
    const string defaultLevel = "data/levels/medium_level.lvl";
    string levelFile;

    if (argc >= 2) {               // argc == 1 means no arguments
        levelFile = argv[1];
        cout << "Loading level from command line: " << levelFile << "\n";
    } else {
        levelFile = defaultLevel;
        cout << "No level specified - using default: " << levelFile << "\n";
    }
 
    loadLevelFile(levelFile.c_str());   
    // convertCharMapToTiles();
    //for debugging printTileGrid();
    //for debugging printTrains();
    initializeSimulation();

    if (DEBUG) {
        cout << "LEVEL NAME: " << LEVEL_NAME << "\n";
        cout << "SEED VALUE: " << SEED_VALUE << "\n";
        cout << "WEATHER: "    << WEATHER    << "\n";
    }

    return 0;
}