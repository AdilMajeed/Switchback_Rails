#include "simulation_state.h"
#include <cstring>

char g_grid[MAX_ROWS][MAX_COLS];
int g_rows = 0;
int g_cols = 0;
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
int g_numtrains = 0;
int g_switch_state[MAX_SWITCHES];
int g_switch_mode[MAX_SWITCHES];
bool g_switch_active[MAX_SWITCHES];
int g_num_spawns = 0;
int g_num_dest = 0;
int g_spawn_x[MAX_TRAINS];
int g_spawn_y[MAX_TRAINS];
int g_dest_x[MAX_TRAINS];
int g_dest_y[MAX_TRAINS];
int g_current_tick = 0;
int g_weather = WEATHER_NORMAL;
int g_seed = 0;
char g_level_name[100] = "";
int g_trains_delivered = 0;
int g_trains_crashed = 0;
void initializeSimulationState() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            g_grid[i][j] = ' ';
        }
    }
    g_rows = 0;
    g_cols = 0;
    
    for (int i = 0; i < MAX_TRAINS; i++) {
        g_train_x[i] = -1;
        g_train_y[i] = -1;
        g_train_state[i] = TRAIN_INACTIVE;
        g_train_spawntick[i] = -1;
    }
    g_numtrains = 0;
    for (int i = 0; i < MAX_SWITCHES; i++) {
        g_switch_active[i] = false;
        g_switch_state[i] = 0;
    }

    g_num_spawns = 0;
    g_num_dest = 0;
    g_current_tick = 0;
    g_trains_delivered = 0;
    g_trains_crashed = 0;
}