#include "io.h"
#include "simulation_state.h"
#include <fstream>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

static inline void trim_cr(string &s) {
    if (!s.empty() && s.back() == '\r') s.pop_back();
}

// ============================================================================
// LOAD LEVEL FILE
// ============================================================================
bool loadLevelFile(const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file: " << filename << endl;
        return false;
    }
    
    initializeSimulationState();
    
    string line, section;
    int mapRow = 0;
    
    while (getline(file, line)) {
        trim_cr(line);
        if (line.empty()) continue;
        
        // Section headers
        if (line.find("NAME:") == 0) { section = "NAME"; continue; }
        if (line.find("ROWS:") == 0) { section = "ROWS"; continue; }
        if (line.find("COLS:") == 0) { section = "COLS"; continue; }
        if (line.find("SEED:") == 0) { section = "SEED"; continue; }
        if (line.find("WEATHER:") == 0) { section = "WEATHER"; continue; }
        if (line.find("MAP:") == 0) { section = "MAP"; mapRow = 0; continue; }
        if (line.find("SWITCHES:") == 0) { section = "SWITCHES"; continue; }
        if (line.find("TRAINS:") == 0) { section = "TRAINS"; continue; }
        
        // Process sections
        if (section == "NAME") {
            strncpy(g_level_name, line.c_str(), 99);
            g_level_name[99] = '\0';
        }
        else if (section == "ROWS") {
            g_rows = atoi(line.c_str());
            if (g_rows > MAX_ROWS) g_rows = MAX_ROWS;
        }
        else if (section == "COLS") {
            g_cols = atoi(line.c_str());
            if (g_cols > MAX_COLS) g_cols = MAX_COLS;
        }
        else if (section == "SEED") {
            g_seed = atoi(line.c_str());
            srand(g_seed);
        }
        else if (section == "WEATHER") {
            if (line.find("NORMAL") != string::npos) g_weather = WEATHER_NORMAL;
            else if (line.find("RAIN") != string::npos) g_weather = WEATHER_RAIN;
            else if (line.find("FOG") != string::npos) g_weather = WEATHER_FOG;
        }
        else if (section == "MAP") {
            if (mapRow < g_rows) {
                for (int col = 0; col < g_cols && col < (int)line.length(); col++) {
                    g_grid[mapRow][col] = line[col];
                    
                    if (line[col] == 'S' && g_num_spawns < MAX_TRAINS) {
                        g_spawn_x[g_num_spawns] = col;
                        g_spawn_y[g_num_spawns] = mapRow;
                        g_num_spawns++;
                    }
                    else if (line[col] == 'D' && g_num_dest < MAX_TRAINS) {
                        g_dest_x[g_num_dest] = col;
                        g_dest_y[g_num_dest] = mapRow;
                        g_num_dest++;
                    }
                }
                mapRow++;
            }
        }
        else if (section == "SWITCHES") {
            char letter, modeStr[64], state0[32], state1[32];
            int init, k0, k1, k2, k3;
            
            if (sscanf(line.c_str(), " %c %s %d %d %d %d %d %s %s",
                      &letter, modeStr, &init, &k0, &k1, &k2, &k3, state0, state1) >= 7) {
                
                int idx = letter - 'A';
                if (idx >= 0 && idx < MAX_SWITCHES) {
                    g_switch_active[idx] = true;
                    g_switch_mode[idx] = (strcmp(modeStr, "GLOBAL") == 0) ? MODE_GLOBAL : MODE_PER_DIR;
                    g_switch_state[idx] = init;
                    g_switch_k[idx][DIR_UP] = k0;
                    g_switch_k[idx][DIR_RIGHT] = k1;
                    g_switch_k[idx][DIR_DOWN] = k2;
                    g_switch_k[idx][DIR_LEFT] = k3;
                    strncpy(g_switch_name0[idx], state0, 31);
                    strncpy(g_switch_name1[idx], state1, 31);
                }
            }
        }
        else if (section == "TRAINS") {
            int tick, x, y, dir, color;
            if (sscanf(line.c_str(), "%d %d %d %d %d", &tick, &x, &y, &dir, &color) == 5) {
                if (g_numtrains < MAX_TRAINS) {
                    int i = g_numtrains;
                    g_train_spawntick[i] = tick;
                    g_train_spawnx[i] = x;
                    g_train_spawny[i] = y;
                    g_train_spawndir[i] = dir;
                    g_train_color[i] = color;
                    g_train_state[i] = TRAIN_INACTIVE;
                    
                    if (color < g_num_dest) {
                        g_train_destx[i] = g_dest_x[color];
                        g_train_desty[i] = g_dest_y[color];
                    }
                    g_numtrains++;
                }
            }
        }
    }
    
    file.close();
    cout << "Loaded: " << g_level_name << endl;
    cout << "Grid: " << g_rows << "x" << g_cols << endl;
    cout << "Trains: " << g_numtrains << endl;
    return true;
}

// ============================================================================
// INITIALIZE LOG FILES
// ============================================================================
void initializeLogFiles() {
    ofstream f("out/trace.csv");
    if (f.is_open()) {
        f << "Tick,TrainID,X,Y,Direction,State\n";
        f.close();
    }
    
    ofstream f2("out/switches.csv");
    if (f2.is_open()) {
        f2 << "Tick,Switch,Mode,State\n";
        f2.close();
    }
    
    ofstream f3("out/signals.csv");
    if (f3.is_open()) {
        f3 << "Tick,Switch,Signal\n";
        f3.close();
    }
}

// ============================================================================
// LOG FUNCTIONS
// ============================================================================
void logTrainTrace() {
    ofstream f("out/trace.csv", ios::app);
    if (!f.is_open()) return;
    
    for (int i = 0; i < g_numtrains; i++) {
        if (g_train_state[i] != TRAIN_INACTIVE) {
            const char* state = "UNKNOWN";
            if (g_train_state[i] == TRAIN_WAITING) state = "WAITING";
            else if (g_train_state[i] == TRAIN_MOVING) state = "MOVING";
            else if (g_train_state[i] == TRAIN_DELIVERED) state = "DELIVERED";
            else if (g_train_state[i] == TRAIN_CRASHED) state = "CRASHED";
            
            f << g_current_tick << "," << i << "," 
              << g_train_x[i] << "," << g_train_y[i] << ","
              << g_train_dir[i] << "," << state << "\n";
        }
    }
    f.close();
}

void logSwitchState() {
    // Stub for now
}

void logSignalState() {
    // Stub for now
}

void writeMetrics() {
    ofstream f("out/metrics.txt");
    if (!f.is_open()) return;
    
    f << "=== SWITCHBACK RAILS METRICS ===\n";
    f << "Level: " << g_level_name << "\n";
    f << "Total Ticks: " << g_current_tick << "\n";
    f << "Trains Delivered: " << g_trains_delivered << "\n";
    f << "Trains Crashed: " << g_trains_crashed << "\n";
    f << "Success Rate: " << (g_numtrains > 0 ? (g_trains_delivered * 100.0 / g_numtrains) : 0) << "%\n";
    
    f.close();
    cout << "Metrics written to out/metrics.txt\n";
}