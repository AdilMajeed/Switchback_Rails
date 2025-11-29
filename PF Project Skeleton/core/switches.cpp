#include "switches.h"
#include "simulation_state.h"
#include "grid.h"
#include "io.h"
#include <cstdlib>


// ============================================================================
// LOGIC: Update Switch Counters
// ============================================================================
// Requirement: "Entering a switch increments a counter... When counter reaches 
// K-value, the switch is queued to flip".
//
// This function should be called by the simulation loop (or move logic) 
// whenever a train successfully enters a switch tile.
void updateSwitchCounter(int switch_idx, int train_dir) {
    if (switch_idx < 0 || switch_idx >= MAX_SWITCHES) return;
    if (!g_switch_active[switch_idx]) return;

    // Determine Mode: GLOBAL vs PER_DIR [cite: 52]
    int mode = g_switch_mode[switch_idx];
    
    // train_dir: 0=UP, 1=RIGHT, 2=DOWN, 3=LEFT
    // We use the train's direction to index the counter in PER_DIR mode.
    int dir_idx = train_dir; 

    // 1. Increment Counter
    int current_val = 0;
    if (mode == MODE_GLOBAL) {
        g_switch_globalcounter[switch_idx]++;
        current_val = g_switch_globalcounter[switch_idx];
    } else {
        g_switch_counter[switch_idx][dir_idx]++;
        current_val = g_switch_counter[switch_idx][dir_idx];
    }

    // 2. Check K-Value
    // Note: In GLOBAL mode, PDF examples show K-values listed, usually we use index 0 
    // or the specific direction index if the file format allows distinct Ks. 
    // Standard approach: PER_DIR uses dir_idx, GLOBAL uses 0 (or mirrors dir_idx).
    // Based on PDF "GLOBAL uses the first K for all directions"[cite: 52].
    int k_idx = (mode == MODE_GLOBAL) ? 0 : dir_idx;
    int k_target = g_switch_k[switch_idx][k_idx];

    // 3. Queue Flip if Target Reached
    if (current_val >= k_target) {
        g_switch_flipqueued[switch_idx] = true;

        // Reset the counter immediately (recommended behavior) [cite: 95]
        if (mode == MODE_GLOBAL) {
            g_switch_globalcounter[switch_idx] = 0;
        } else {
            g_switch_counter[switch_idx][dir_idx] = 0;
        }
    }
}

// ============================================================================
// LOGIC: Apply Queued Flips
// ============================================================================
// Requirement: "The flip applies after movement in the same tick"[cite: 47].
void applySwitchFlips() {
    for (int i = 0; i < MAX_SWITCHES; ++i) {
        // Only valid switches
        if (!g_switch_active[i]) continue;

        if (g_switch_flipqueued[i]) {
            // Toggle State (0 -> 1, 1 -> 0)
            g_switch_state[i] = !g_switch_state[i];
            
            // Clear the queue flag
            g_switch_flipqueued[i] = false;

            // Update Metric
            g_switch_totalflip++;
        }
    }
}