#include "simulation_state.h"
#include <cstring>

// ============================================================================
// SIMULATION_STATE.CPP - Global state definitions
// ============================================================================

// ----------------------------------------------------------------------------
// GRID
// ----------------------------------------------------------------------------
 char grid[max_Rows][max_Columns];
 int grid_rows;
 int grid_cols;

// ----------------------------------------------------------------------------
// TRAINS
// ----------------------------------------------------------------------------
int num_trains;
int train_x[max_Trains];
 int train_y[max_Trains];
 int train_direction[max_Trains];
 int train_color[max_Trains];
int train_spawn_tick[max_Trains];
int train_status[max_Trains];
int train_dest_x[max_Trains];      
int train_dest_y[max_Trains];      
int train_next_direction[max_Trains]; 
int train_next_x[max_Trains];      
int train_next_y[max_Trains];

// ----------------------------------------------------------------------------
// SWITCHES
// ----------------------------------------------------------------------------
int switch_mode[max_Switches];
 int switch_state[max_Switches];
int switch_k_values[max_Switches][4];
int switch_counters[max_Switches][4];   // Current count for [Switch][EntryDir]
bool switch_pending_flip[max_Switches];
// ----------------------------------------------------------------------------
// SPAWN AND DESTINATION POINTS
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// SIMULATION PARAMETERS
// ----------------------------------------------------------------------------
int current_tick;
// ----------------------------------------------------------------------------
// METRICS
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// EMERGENCY HALT
// ----------------------------------------------------------------------------
bool emergencyActive = false;
int emergencyTimer = 0;
// ============================================================================
// INITIALIZE SIMULATION STATE
// ============================================================================
// ----------------------------------------------------------------------------
// Resets all global simulation state.
// ----------------------------------------------------------------------------
// Called before loading a new level.
// ----------------------------------------------------------------------------
void initializeSimulationState() {
    grid_cols =0;
    grid_rows = 0;
    num_trains =0;
    current_tick =0;
    emergencyActive = false;
    emergencyTimer =0;
    for (int i = 0; i < max_Rows; i++) {
        for (int j = 0; j < max_Columns; j++) {
            grid[i][j] = ' '; 
        }
    }
    for (int i = 0; i < max_Trains; i++) {
        train_status[i] = 0;
        train_x[i] = 0;
        train_y[i] = 0;
        train_direction[i] = 0;
        train_spawn_tick[i] = 0;
        train_next_x[i] = 0;
        train_next_y[i] = 0;
        train_next_direction[i] = 0;
        
    }
    for (int i = 0; i < max_Switches; i++) {
        switch_state[i] = 0;       
        switch_pending_flip[i] = false;
        for (int k = 0; k < 4; k++) {
            switch_counters[i][k] = 0;
        }
    }
}
