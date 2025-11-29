#include "io.h"
#include "simulation_state.h"
#include "grid.h"
#include <fstream>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
using namespace std;


// ============================================================================
// IO.CPP - Level I/O and logging
// ============================================================================

// ----------------------------------------------------------------------------
// LOAD LEVEL FILE
// ----------------------------------------------------------------------------
// Load a .lvl file into global state.
// ----------------------------------------------------------------------------
bool loadLevelFile( string filename )
 {
    ifstream file(filename); 
    
    if (!file.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return false;
    }

    string word;
    string cell="";
    string line;

    while(file >> word)
    {
        if(word=="ROWS:")
        file >> grid_rows;
        else if(word=="COLS:")
        file >> grid_cols;
        else if(word=="MAP:")
        {
            string dummy;
            getline(file, dummy); // to move to next line after MAP;
            for(int i=0;i<grid_rows;i++)
            {
                getline(file, line);
                for(int j=0;j<grid_cols;j++)
                {
                    grid[i][j]=line[j];
                }
            }
        }
        else if(word=="SWITCHES:")
        {
            while (file>>word){
                if (word == "TRAINS:"){
                    goto READ_TRAINS;
                }
            
            char id = word[0];
                int idx = getSwitchIndex(id); // Get switch index (0-25)
                
                if (idx >= 0) {
                    string modeStr;
                    file >> modeStr; // Read "PER_DIR" or "GLOBAL"
                    
                    if (modeStr == "PER_DIR") 
                    switch_mode[idx] = 0;
                    else 
                    switch_mode[idx] = 1;

                   
                    file >> switch_state[idx]; // Read initial state 0 or 1

                    // Read the 4 K-values (Up, Right, Down, Left)
                    file >> switch_k_values[idx][0];
                    file >> switch_k_values[idx][1];
                    file >> switch_k_values[idx][2];
                    file >> switch_k_values[idx][3];

                    string temp;
                    file >> temp ; // Read the data about turn
                }
        }
    }
        else if(word=="TRAINS:")
        {
            READ_TRAINS:
            while (num_trains < max_Trains && file>>word) 
            {
                    train_spawn_tick[num_trains] = stoi(word);
                    
                    
                    file >> train_x[num_trains];
                    file >> train_y[num_trains];
                    file >> train_direction[num_trains];
                   file >> train_color [num_trains];

                    // 3. Set Status to INACTIVE (it waits for its spawn tick)
                   train_status[num_trains] = 0; 
                    

                    // 5. Count this train
                    num_trains++;
        }

    }
}
file.close();
initializeLogFiles();
return true;
 }
// ----------------------------------------------------------------------------
// INITIALIZE LOG FILES
// ----------------------------------------------------------------------------
// Create/clear CSV logs with headers.
// ----------------------------------------------------------------------------
void initializeLogFiles() {
    
    
}

// ----------------------------------------------------------------------------
// LOG TRAIN TRACE
// ----------------------------------------------------------------------------
// Append tick, train id, position, direction, state to trace.csv.
// ----------------------------------------------------------------------------
void logTrainTrace() {
}

// ----------------------------------------------------------------------------
// LOG SWITCH STATE
// ----------------------------------------------------------------------------
// Append tick, switch id/mode/state to switches.csv.
// ----------------------------------------------------------------------------
void logSwitchState() {
}

// ----------------------------------------------------------------------------
// LOG SIGNAL STATE
// ----------------------------------------------------------------------------
// Append tick, switch id, signal color to signals.csv.
// ----------------------------------------------------------------------------
void logSignalState() {
}

// ----------------------------------------------------------------------------
// WRITE FINAL METRICS
// ----------------------------------------------------------------------------
// Write summary metrics to metrics.txt.
// ----------------------------------------------------------------------------
void writeMetrics() {
}
