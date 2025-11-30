#include "io.h"
#include "simulation_state.h"
#include <fstream>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

bool loadLevelFile(const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return false;
    }
    
    initializeSimulationState();
    
    string line, section;
    int mapRow = 0;
    
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        
        if (line.find("NAME:") == 0) { section = "NAME"; continue; }
        if (line.find("ROWS:") == 0) { section = "ROWS"; continue; }
        if (line.find("COLS:") == 0) { section = "COLS"; continue; }
        if (line.find("SEED:") == 0) { section = "SEED"; continue; }
        if (line.find("MAP:") == 0) { section = "MAP"; mapRow = 0; continue; }
        if (line.find("SWITCHES:") == 0) { section = "SWITCHES"; continue; }
        if (line.find("TRAINS:") == 0) { section = "TRAINS"; continue; }
        
        if (section == "NAME") {
            strncpy(g_level_name, line.c_str(), 99);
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
    cout << "✓ Loaded: " << g_level_name << endl;
    cout << "✓ Grid: " << g_rows << "x" << g_cols << endl;
    cout << "✓ Trains: " << g_numtrains << endl;
    return true;
}
void initializeLogFiles() {
    ofstream f("out/trace.csv");
    if (f.is_open()) {
        f << "Tick,TrainID,X,Y,Direction,State\n";
        f.close();
    }
}

void logTrainTrace() {
    ofstream f("out/trace.csv", ios::app);
    if (!f.is_open()) return;
    
    for (int i = 0; i < g_numtrains; i++) {
        if (g_train_state[i] != TRAIN_INACTIVE) {
            const char* state = "MOVING";
            if (g_train_state[i] == TRAIN_DELIVERED) state = "DELIVERED";
            if (g_train_state[i] == TRAIN_CRASHED) state = "CRASHED";
            
            f << g_current_tick << "," << i << "," 
              << g_train_x[i] << "," << g_train_y[i] << ","
              << g_train_dir[i] << "," << state << "\n";
        }
    }
    f.close();
}
void writeMetrics() {
    ofstream f("out/metrics.txt");
    if (!f.is_open()) return;
    f << " SWITCHBACK RAILS METRICS "<<endl;
    f << "Level: " << g_level_name <<endl;
    f << "Total Ticks: " << g_current_tick <<endl;
    f << "Trains Delivered: " << g_trains_delivered <<endl;
    f << "Trains Crashed: " << g_trains_crashed <<endl;
    f << "Success Rate: " << (g_numtrains > 0 ? (g_trains_delivered * 100.0 / g_numtrains) : 0) << "%\n";
    f.close();
}