#include "switches.h"
#include "simulation_state.h"
#include "grid.h"
#include "io.h"

// ============================================================================
// SWITCHES.CPP - Switch management
// ============================================================================

// ----------------------------------------------------------------------------
// UPDATE SWITCH COUNTERS
// ----------------------------------------------------------------------------
// Increment counters for trains entering switches.
// ----------------------------------------------------------------------------
void updateSwitchCounters() {
    for(int i=0; i<num_trains; i++)
    {
        if (train_status[i] != STATUS_ACTIVE) continue;

        int x = train_x[i];
        int y = train_y[i];

        if (isSwitchTile(grid[y][x]))
        {
            char tile = grid[y][x];
            int idx = getSwitchIndex(tile); // to convert character into index 0-25

            int entry_dir = (train_direction[i] + 2) % 4; // entry direction

            if (switch_mode[idx] == MODE_GLOBAL) {
                switch_counters[idx][0]++; // Global uses index 0
            } else {
                switch_counters[idx][entry_dir]++; // Per-direction
            }
        }
    }
}

// ----------------------------------------------------------------------------
// QUEUE SWITCH FLIPS
// ----------------------------------------------------------------------------
// Queue flips when counters hit K.
// ----------------------------------------------------------------------------
void queueSwitchFlips() {
   for (int i = 0; i < max_Switches; i++) {
        bool needs_flip = false;

        if (switch_mode[i] == MODE_GLOBAL)
        {
            
            if (switch_counters[i][0] >= switch_k_values[i][0]) 
            {
                needs_flip = true;
            }
        } 
        else 
        {
            for (int dir = 0; dir < 4; dir++) {
                if (switch_counters[i][dir] >= switch_k_values[i][dir]) {
                    needs_flip = true;
                    break; 
                }
            }
        }

        // If limit reached, mark for flipping later
        if (needs_flip) {
            switch_pending_flip[i] = true;
        }
    }
}

// ----------------------------------------------------------------------------
// APPLY DEFERRED FLIPS
// ----------------------------------------------------------------------------
// Apply queued flips after movement.
// ----------------------------------------------------------------------------
void applyDeferredFlips() {
    for (int i = 0; i < max_Switches; i++) {
        if (switch_pending_flip[i]) {
        
            if (switch_state[i] == 0) switch_state[i] = 1;
            else switch_state[i] = 0;

            
            for (int dir = 0; dir < 4; dir++) {
                switch_counters[i][dir] = 0;
            }

            
            switch_pending_flip[i] = false;
        }
    }
}

// ----------------------------------------------------------------------------
// UPDATE SIGNAL LIGHTS
// ----------------------------------------------------------------------------
// Update signal colors for switches.
// ----------------------------------------------------------------------------
void updateSignalLights() {
}

// ----------------------------------------------------------------------------
// TOGGLE SWITCH STATE (Manual)
// ----------------------------------------------------------------------------
// Manually toggle a switch state.
// ----------------------------------------------------------------------------
void toggleSwitchState( int switch_index) {
    if (switch_index >= 0 && switch_index < max_Switches) 
    {
        
        if (switch_state[switch_index] == 0) {
            switch_state[switch_index] = 1;
        } else {
            switch_state[switch_index] = 0;
        }
    }
}

// ----------------------------------------------------------------------------
// GET SWITCH STATE FOR DIRECTION
// ----------------------------------------------------------------------------
// Return the state for a given direction.
// ----------------------------------------------------------------------------
int getSwitchStateForDirection(int switch_index) {
    if (switch_index < 0 || switch_index >= max_Switches) {
        return 0; 
    }
    
    return switch_state[switch_index];
}