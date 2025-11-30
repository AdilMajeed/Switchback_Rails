#include "simulation.h"
#include "simulation_state.h"
#include "io.h"
#include <iostream>

using namespace std;
void printGrid() {
    cout << " TICK: " << g_current_tick <<endl;
    
    for (int y = 0; y < g_rows; y++) {
        cout << "  ";
        for (int x = 0; x < g_cols; x++) {
            bool trainHere = false;
            
            for (int t = 0; t < g_numtrains; t++) {
                if (g_train_state[t] == TRAIN_MOVING && 
                    g_train_x[t] == x && g_train_y[t] == y) {
                    cout << (char)('0' + (t % 10));
                    trainHere = true;
                    break;
                }
            }
            
            if (!trainHere) {
                cout << g_grid[y][x];
            }
        }
        cout <<endl;
    }
    cout << "\nStatus: Delivered=" << g_trains_delivered << "Crashed=" << g_trains_crashed <<endl;
void initializeSimulation() {
    g_current_tick = 0;
    g_trains_delivered = 0;
    g_trains_crashed = 0;
    
    for (int i = 0; i < g_numtrains; i++) {
        g_train_state[i] = TRAIN_INACTIVE;
    }
    cout << "Simulation initialized"<<endl;
void simulateOneTick() {
    g_current_tick++;
    for (int i = 0; i < g_numtrains; i++) {
        if (g_train_state[i] == TRAIN_INACTIVE && 
            g_train_spawntick[i] == g_current_tick) {
            g_train_x[i] = g_train_spawnx[i];
            g_train_y[i] = g_train_spawny[i];
            g_train_dir[i] = g_train_spawndir[i];
            g_train_state[i] = TRAIN_MOVING;
            cout << "Train " << i << " spawned!"<<endl;
        }
    }
    for (int i = 0; i < g_numtrains; i++) {
        if (g_train_state[i] == TRAIN_MOVING) {
            if (g_train_x[i] < g_train_destx[i]) {
                g_train_x[i]++;
                g_train_dir[i] = DIR_RIGHT;
            }
            else if (g_train_x[i] > g_train_destx[i]) {
                g_train_x[i]--;
                g_train_dir[i] = DIR_LEFT;
            }
            else if (g_train_y[i] < g_train_desty[i]) {
                g_train_y[i]++;
                g_train_dir[i] = DIR_DOWN;
            }
            else if (g_train_y[i] > g_train_desty[i]) {
                g_train_y[i]--;
                g_train_dir[i] = DIR_UP;
            }
            if (g_train_x[i] == g_train_destx[i] && 
                g_train_y[i] == g_train_desty[i]) {
                g_train_state[i] = TRAIN_DELIVERED;
                g_trains_delivered++;
                cout << "Train " << i << " delivered!\n";
            }
        }
    }
    logTrainTrace();
    printGrid();
}
bool isSimulationComplete() {
    int completed = 0;
    for (int i = 0; i < g_numtrains; i++) {
        if (g_train_state[i] == TRAIN_DELIVERED || 
            g_train_state[i] == TRAIN_CRASHED) {
            completed++;
        }
    }
    return (completed == g_numtrains);
}