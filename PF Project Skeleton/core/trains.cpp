#include "trains.h"
#include "simulation_state.h"
#include "grid.h"
#include "switches.h"
#include <cstdlib>
#include <iostream>
using namespace std;

// ============================================================================
// TRAINS.CPP - Train logic
// ============================================================================

// Storage for planned moves (for collisions).

// Previous positions (to detect switch entry).

// ----------------------------------------------------------------------------
// SPAWN TRAINS FOR CURRENT TICK
// ----------------------------------------------------------------------------
// Activate trains scheduled for this tick.
// ----------------------------------------------------------------------------
void spawnTrainsForTick() {
    
for (int i =0 ;i<num_trains;i++){
        if (train_status[i] == 0 && train_spawn_tick[i] == current_tick  ){
            int spawnX = train_x[i];
            int spawnY = train_y[i];

            bool Occupied = false;
            for (int j = 0;j<num_trains;j++){
                if (train_status[j] == 1 && train_x[j] == spawnX && train_y[j] == spawnY){
                    Occupied = true;
                    break;
                }
            }
            if (Occupied == true){
                train_spawn_tick[i]++;
                continue;
            
            }
            else {
                train_status[i] = 1;
                cout<<"train "<<i<<"spawned at"<<"("<<spawnX<<","<<spawnY<<")";
            }
        }
        

    }
}

// ----------------------------------------------------------------------------
// DETERMINE NEXT POSITION for a train
// ----------------------------------------------------------------------------
// Compute next position/direction from current tile and rules.
// ----------------------------------------------------------------------------
bool determineNextPosition(int trainID) {
    if (train_status[trainID] == 0){
        return false;
    }

    int currentDirection = train_direction[trainID];
    int currentX = train_x[trainID];
    int currentY = train_y[trainID];
    char tile = grid[currentX][currentY];

    int nextDirection = currentDirection;

    if (tile == '+'){
        nextDirection = getSmartDirectionAtCrossing(trainID,currentDirection);
    }
    else {
        nextDirection = getNextDirection(trainID,currentDirection);
    }
    int nextX = currentX;
    int nextY = currentY;

    if (nextDirection== 0){
        nextY--;
    }
    else if (nextDirection == 1){
        nextX++;
    }
    else if (nextDirection == 2){
        nextY++;
    }
    else if (nextDirection == 3){
        nextX--;
    }

    train_next_x[trainID] = nextX;
    train_next_y[trainID] = nextY;
    train_next_direction[trainID] = nextDirection;
    return true;

    


}

// ----------------------------------------------------------------------------
// GET NEXT DIRECTION based on current tile and direction
// ----------------------------------------------------------------------------
// Return new direction after entering the tile.
// ----------------------------------------------------------------------------
int getNextDirection(int trainID, int currentDirection) {
    int currentX = train_x[trainID];
    int currentY = train_y[trainID];
    char tile = grid[currentX][currentY];
    int nextDirection = currentDirection;
    if (tile == '/'){
        if (currentDirection == 0){
            nextDirection = 1;
        }
        else if (currentDirection == 1){
            nextDirection = 0;
        }
        else if (currentDirection == 2){
            nextDirection = 3;
        }
        else if (currentDirection == 3){
            nextDirection = 2;
        }
    }
    else if (tile == '\\'){
        if (currentDirection ==0 ){
            nextDirection = 3;
        }
        else if (currentDirection ==  3){
            nextDirection = 0;
        }
        else if (currentDirection == 1){
            nextDirection = 2;
        }
        else if (currentDirection == 2){
            nextDirection = 1;
        }

    }
    else if (tile >= 'A' && tile <= 'Z'){
        int switchIndex = getSwitchIndex(tile);
        if (switch_state[switchIndex] == 1){
            nextDirection = (currentDirection+1)%4;
        }
    }
    return nextDirection;
}

// ----------------------------------------------------------------------------
// SMART ROUTING AT CROSSING - Route train to its matched destination
// ----------------------------------------------------------------------------
// Choose best direction at '+' toward destination.
// ----------------------------------------------------------------------------
int getSmartDirectionAtCrossing(int trainID,int currentDirection) {
    int bestDirection = currentDirection;
    int minDistance = 99999;
    //peeche konsidirection hai,u turn forbiden
    int backwardDirection = -1;

    if (currentDirection == 0){ // up ka ulta down 
        backwardDirection = 2;
    }
    else if (currentDirection == 1){ //right ka ulta left
        backwardDirection = 3;
    }
    else if (currentDirection == 2){
        backwardDirection = 0;
    } 
    else if (currentDirection == 3){
        backwardDirection = 1;
    }
    for (int testDirection = 0;testDirection <4;testDirection ++){
        if (testDirection == backwardDirection){
            continue;
        }

        int tempX = train_x[trainID];
        int tempY = train_y[trainID];

        if (testDirection == 0){
            tempY--;
        }
        else if (testDirection == 1){
            tempX++;
        }
        else if (testDirection == 2){
            tempY++;
        }
        else if (testDirection == 3){
            tempX--;
        }
        if (isInBounds(tempX,tempY) && grid[tempY][tempX] != ' '){
            int distance1 = tempX - train_dest_x[trainID];
            if (distance1 < 0){
                distance1 = -distance1;
            } 
            int distance2 = tempY - train_dest_y[trainID];
            if (distance2 < 0){
                distance2 = -distance2;
            }
            int totalDistance = distance1 + distance2;
            if (totalDistance < minDistance){
                minDistance = totalDistance;
                bestDirection = testDirection;
            }
        }


    }
    return bestDirection;
}

// ----------------------------------------------------------------------------
// DETERMINE ALL ROUTES (PHASE 2)
// ----------------------------------------------------------------------------
// Fill next positions/directions for all trains.
// ----------------------------------------------------------------------------
void determineAllRoutes() {
    if (emergencyActive == true){
        for (int i = 0;i<num_trains;i++){
            if (train_status[i] == 1){
                train_next_x[i] = train_x[i];
                train_next_y[i] = train_y[i];
                train_next_direction[i] = train_direction[i];
            }
        }
        return;
    }
    for (int i =0;i<num_trains;i++){
        determineNextPosition(i);
    }
}

// ----------------------------------------------------------------------------
// MOVE ALL TRAINS (PHASE 5)
// ----------------------------------------------------------------------------
// Move trains; resolve collisions and apply effects.
// ----------------------------------------------------------------------------
void moveAllTrains() {
    determineAllRoutes(); 
    detectCollisions();  
    for (int i = 0; i < num_trains; i++) {
        if (train_status[i] == 1) {
            train_x[i] = train_next_x[i];
            train_y[i] = train_next_y[i];
            train_direction[i] = train_next_direction[i];
        }
    }
    updateEmergencyHalt();
}

// ----------------------------------------------------------------------------
// DETECT COLLISIONS WITH PRIORITY SYSTEM
// ----------------------------------------------------------------------------
// Resolve same-tile, swap, and crossing conflicts.
// ----------------------------------------------------------------------------
void detectCollisions() {
    for (int i = 0; i < num_trains; i++) {
        if (train_status[i] != 1) {
            continue;
        } 

        for (int j = i + 1; j < num_trains; j++) {
            if (train_status[j] != 1) {
                continue;
            }

            bool sameDestination = false;
            if (train_next_x[i] == train_next_x[j] && train_next_y[i] == train_next_y[j]) sameDestination = true;
            else if (train_next_x[i] == train_x[j] && train_next_y[i] == train_y[j] && train_next_x[j] == train_x[i] && train_next_y[j] == train_y[i]){
                        sameDestination = true;
                     } 

            if (sameDestination) {
                int temp1 = train_x[i] - train_dest_x[i];
                if (temp1 < 0 ){
                    temp1 = -temp1;
                }
                int temp2 = train_y[i] - train_dest_y[i];
                if (temp2 < 0){
                    temp2 = -temp2;
                }
                int temp3 = train_x[j] - train_dest_x[j];
                if (temp3 < 0){
                    temp3 = -temp3;
                }
                int temp4 = train_y[j] - train_dest_y[j];
                if (temp4 < 0){
                    temp4 = -temp4; 
                }

                int distance1 = temp1 + temp2;
                int distance2 = temp3 + temp4;

                if (distance1 > distance2) { 
                     train_next_x[j] = train_x[j]; 
                     train_next_y[j] = train_y[j];
                } else { 
                     train_next_x[i] = train_x[i]; 
                     train_next_y[i] = train_y[i];
                }
            }
        }
    }
}

// ----------------------------------------------------------------------------
// CHECK ARRIVALS
// ----------------------------------------------------------------------------
// Mark trains that reached destinations.
// ----------------------------------------------------------------------------
void checkArrivals() { 
    for (int i = 0; i < num_trains; i++) {
        if (train_status[i] == 1) {
            // Agar current position == destination position hoagye tou
            if (train_x[i] == train_dest_x[i] && train_y[i] == train_dest_y[i]) {
                cout << "Train" << i << " ARRIVED!" << endl;
                train_status[i] = 2; 
            }
        }
    }
}

// ----------------------------------------------------------------------------
// APPLY EMERGENCY HALT
// ----------------------------------------------------------------------------
// Apply halt to trains in the active zone.
// ----------------------------------------------------------------------------
void applyEmergencyHalt() {
    if (emergencyActive == false) {
        emergencyActive = true;
        emergencyTimer = 10; 
        cout <<"emergency halt!"<< endl;
    }
}

// ----------------------------------------------------------------------------
// UPDATE EMERGENCY HALT
// ----------------------------------------------------------------------------
// Decrement timer and disable when done.
// ----------------------------------------------------------------------------
void updateEmergencyHalt() {
    if (emergencyActive == true) {
        emergencyTimer--;
        if (emergencyTimer <= 0) {
            emergencyActive = false; 
            cout << "Halt Lifted." << endl;
        }
    }
}
