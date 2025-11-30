#include "simulation.h"
#include "simulation_state.h"
#include "trains.h"
#include "switches.h"
#include "io.h"
#include <cstdlib>
#include <ctime>

// ============================================================================
// SIMULATION.CPP - Implementation of main simulation logic
// ============================================================================

// ----------------------------------------------------------------------------
// INITIALIZE SIMULATION
// ----------------------------------------------------------------------------

void initializeSimulation() {
    srand(time(0));
    initializeSimulationState();
}

// ----------------------------------------------------------------------------
// SIMULATE ONE TICK
// ----------------------------------------------------------------------------

void simulateOneTick() {
    current_tick++;
    spawnTrainsForTick();
    updateSwitchCounters();
    queueSwitchFlips();
    moveAllTrains();
    checkArrivals();
    logTrainTrace();  
    logSwitchState(); 
    logSignalState(); 
}

// ----------------------------------------------------------------------------
// CHECK IF SIMULATION IS COMPLETE
// ----------------------------------------------------------------------------

bool isSimulationComplete() {
    if (num_trains == 0){
        return false;
    }
    for (int i = 0; i < num_trains; i++) {
        if (train_status[i] == 0 || train_status[i] == 1) {
            return false; 
        }
    }
    return true;
}
