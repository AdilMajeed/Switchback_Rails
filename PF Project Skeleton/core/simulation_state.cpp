#include "simulation_state.h"
#include <cstring>

// ============================================================================
// GLOBAL VARIABLE DEFINITIONS
// ============================================================================

// Grid
char g_grid[MAX_ROWS][MAX_COLS];
int g_rows;
int g_cols;

// Trains
int g_train_x[MAX_TRAINS];
int g_train_y[MAX_TRAINS];
int g_train_dir[MAX_TRAINS];
int g_train_state[MAX_TRAINS];
int g_train_spawntick[MAX_TRAINS];
int g_train_spawnx[MAX_TRAINS];
int g_train_spawny[MAX_TRAINS];
int g_train_spawndir[MAX_TRAINS];
int g_train_destx[MAX_TRAINS];
int g_train_desty[MAX_TRAINS];
int g_train_color[MAX_TRAINS];
int g_numtrains;

// Switches
int g_switch_state[MAX_SWITCHES];
int g_switch_mode[MAX_SWITCHES];
int g_switch_k[MAX_SWITCHES][4];
int g_switch_counter[MAX_SWITCHES][4];
int g_switch_globalcounter[MAX_SWITCHES];
bool g_switch_active[MAX_SWITCHES];
bool g_switch_flipqueued[MAX_SWITCHES];
int g_switch_signal[MAX_SWITCHES];
char g_switch_name0[MAX_SWITCHES][32];
char g_switch_name1[MAX_SWITCHES][32];

// Spawn/Dest points
int g_spawn_x[MAX_TRAINS];
int g_spawn_y[MAX_TRAINS];
int g_num_spawns;

int g_dest_x[MAX_TRAINS];
int g_dest_y[MAX_TRAINS];
int g_num_dest;

// Simulation
int g_current_tick;
int g_weather;
int g_seed;
char g_level_name[100];

// Metrics
int g_trains_delivered;
int g_trains_crashed;
int g_waittotal;
int g_switch_totalflip;

// Initialization
void initializeSimulationState() {
    g_current_tick = 0;
    g_numtrains = 0;
    g_num_spawns = 0;
    g_num_dest = 0;
    g_trains_delivered = 0;
    g_trains_crashed = 0;
    g_waittotal = 0;
    g_switch_totalflip = 0;
    
    g_weather = WEATHER_NORMAL;
    g_seed = 0;
    g_level_name[0] = '\0';

    for (int i = 0; i < MAX_TRAINS; ++i) {
        g_train_state[i] = TRAIN_INACTIVE;
    }

    for (int i = 0; i < MAX_SWITCHES; ++i) {
        g_switch_active[i] = false;
        g_switch_flipqueued[i] = false;
        g_switch_signal[i] = SIGNAL_GREEN;
        g_switch_globalcounter[i] = 0;
        
        for (int d = 0; d < 4; ++d) {
            g_switch_counter[i][d] = 0;
            g_switch_k[i][d] = 1; 
        }
    }
}