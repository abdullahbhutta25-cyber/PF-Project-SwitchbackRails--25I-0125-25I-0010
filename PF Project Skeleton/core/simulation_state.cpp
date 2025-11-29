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
void initializeSimulationState() 
{
    num_trains = 0;
    grid_rows = 0;
    grid_cols = 0;
    current_tick = 0;

    
}


