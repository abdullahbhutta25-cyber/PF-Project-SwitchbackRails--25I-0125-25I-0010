#include "grid.h"
#include "simulation_state.h"

// ============================================================================
// GRID.CPP - Grid utilities
// ============================================================================
// hello ali manzar is my name
// ----------------------------------------------------------------------------
// Check if a position is inside the grid.
// ----------------------------------------------------------------------------
// Returns true if x,y are within bounds.
// ----------------------------------------------------------------------------
bool isInBounds(int x,int y) {
    //x cannot be negative as grid[-1][anynumber] dont exist, also same case for y  , grid[anynumber][-1] dont exists. x should be less then the columns length as if the columns were 5. x should be less than 5,as 5 out of bound, same case for y
    return x>=0&&x<grid_cols&&y>=0&&y<grid_rows;
    
}

// ----------------------------------------------------------------------------
// Check if a tile is a track tile.
// ----------------------------------------------------------------------------
// Returns true if the tile can be traversed by trains.
// ----------------------------------------------------------------------------
bool isTrackTile(char tile) {
    //conditions
    if (tile == '-' || tile == '|' || tile == '/' || tile == '\\' || tile == '+' || tile == 'S' || tile == 'D' || tile == '='){
        return true;
    }
    if (tile >= 'A' && tile <= 'Z'){
        return true;
    }
    return false;
}

// ----------------------------------------------------------------------------
// Check if a tile is a switch.
// ----------------------------------------------------------------------------
// Returns true if the tile is 'A'..'Z'.
// ----------------------------------------------------------------------------
bool isSwitchTile(char tile) {
    if (tile >='A' && tile <= 'Z'){
        return true;
    } 
    return false;
}

// ----------------------------------------------------------------------------
// Get switch index from character.
// ----------------------------------------------------------------------------
// Maps 'A'..'Z' to 0..25, else -1.
// ----------------------------------------------------------------------------
int getSwitchIndex(char title) {
    if (title >='A' && title<='Z'){
        return title -65;
    }
    return -1;

}

// ----------------------------------------------------------------------------
// Check if a position is a spawn point.
// ----------------------------------------------------------------------------
// Returns true if x,y is a spawn.
// ----------------------------------------------------------------------------
bool isSpawnPoint() {
}

// ----------------------------------------------------------------------------
// Check if a position is a destination.
// ----------------------------------------------------------------------------
// Returns true if x,y is a destination.
// ----------------------------------------------------------------------------
bool isDestinationPoint() {
}

// ----------------------------------------------------------------------------
// Toggle a safety tile.
// ----------------------------------------------------------------------------
// Returns true if toggled successfully.
// ----------------------------------------------------------------------------
bool toggleSafetyTile() {
}
