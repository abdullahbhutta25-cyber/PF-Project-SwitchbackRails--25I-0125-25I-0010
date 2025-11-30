#ifndef SIMULATION_STATE_H
#define SIMULATION_STATE_H

// ============================================================================
// SIMULATION_STATE.H - Global constants and state
// ============================================================================

// CONSTANTS (Using your naming convention)
const int max_Rows = 40;
const int max_Columns = 80;
const int max_Trains = 50;
const int max_Switches = 26;

const int DIR_up = 0;
const int DIR_right = 1;
const int DIR_down = 2;
const int DIR_left = 3;

const int STATUS_INACTIVE = 0;
const int STATUS_ACTIVE = 1;
const int STATUS_ARRIVED = 2;
const int STATUS_CRASHED = 3;
const int STATUS_WAITING = 4;

const int MODE_PER_DIR = 0;    
const int MODE_GLOBAL = 1;

// ----------------------------------------------------------------------------
// GRID CONSTANTS
// ----------------------------------------------------------------------------
extern char grid[max_Rows][max_Columns];
extern int grid_rows;
extern int grid_cols;

// ----------------------------------------------------------------------------
// TRAIN CONSTANTS
// ----------------------------------------------------------------------------
extern int num_trains;
extern int train_x[max_Trains];
extern int train_y[max_Trains];
extern int train_direction[max_Trains];
extern int train_color[max_Trains];
extern int train_spawn_tick[max_Trains];
extern int train_status[max_Trains];
extern int train_dest_x[max_Trains];
extern int train_dest_y[max_Trains];
extern int train_next_direction[max_Trains];
extern int train_next_x[max_Trains];
extern int train_next_y[max_Trains];

// ----------------------------------------------------------------------------
// SWITCH CONSTANTS
// ----------------------------------------------------------------------------
extern int switch_mode[max_Switches];
extern int switch_state[max_Switches];
extern int switch_k_values[max_Switches][4];
extern int switch_counters[max_Switches][4];
extern bool switch_pending_flip[max_Switches];

// ----------------------------------------------------------------------------
// SIMULATION PARAMETERS
// ----------------------------------------------------------------------------
extern int current_tick;
extern bool emergencyActive;
extern int emergencyTimer;

// ----------------------------------------------------------------------------
// INITIALIZATION
// ----------------------------------------------------------------------------
void initializeSimulationState();

#endif