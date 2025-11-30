#ifndef SIMULATION_STATE_H
#define SIMULATION_STATE_H

const int MAX_ROWS = 64;
const int MAX_COLS = 64;
const int MAX_TRAINS = 32;
const int MAX_SWITCHES = 26;
const int DIR_UP = 0;
const int DIR_RIGHT = 1;
const int DIR_DOWN = 2;
const int DIR_LEFT = 3;
const int TRAIN_INACTIVE = 0;
const int TRAIN_WAITING = 1;
const int TRAIN_MOVING = 2;
const int TRAIN_DELIVERED = 4;
const int TRAIN_CRASHED = 5;
const int MODE_PER_DIR = 0;
const int MODE_GLOBAL = 1;
const int WEATHER_NORMAL = 0;
const int SIGNAL_GREEN = 0;
extern char g_grid[MAX_ROWS][MAX_COLS];
extern int g_rows;
extern int g_cols;
extern int g_train_x[MAX_TRAINS];
extern int g_train_y[MAX_TRAINS];
extern int g_train_dir[MAX_TRAINS];
extern int g_train_state[MAX_TRAINS];
extern int g_train_spawntick[MAX_TRAINS];
extern int g_train_spawnx[MAX_TRAINS];
extern int g_train_spawny[MAX_TRAINS];
extern int g_train_spawndir[MAX_TRAINS];
extern int g_train_destx[MAX_TRAINS];
extern int g_train_desty[MAX_TRAINS];
extern int g_train_color[MAX_TRAINS];
extern int g_numtrains;
extern int g_switch_state[MAX_SWITCHES];
extern int g_switch_mode[MAX_SWITCHES];
extern bool g_switch_active[MAX_SWITCHES];
extern int g_num_spawns;
extern int g_num_dest;
extern int g_spawn_x[MAX_TRAINS];
extern int g_spawn_y[MAX_TRAINS];
extern int g_dest_x[MAX_TRAINS];
extern int g_dest_y[MAX_TRAINS];
extern int g_current_tick;
extern int g_weather;
extern int g_seed;
extern char g_level_name[100];
extern int g_trains_delivered;
extern int g_trains_crashed;
void initializeSimulationState();

#endif