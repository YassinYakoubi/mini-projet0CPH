#ifndef SIMULATION_H
#define SIMULATION_H

#include "common.h"
#include "config.h"
#include "grid.h"
#include "robot.h"

// Simulation results structure
typedef struct {
    int iterations_run;
    int arrived_count;
    int blocked_count;
    double execution_time;
} SimulationResult;

// Run sequential robot simulation
SimulationResult simulation_run_seq(const Config *config);

// Run OpenMP robot simulation
SimulationResult simulation_run_openmp(const Config *config, int num_threads);

// Run MPI robot simulation (bonus)
SimulationResult simulation_run_mpi(const Config *config);

// Core proposal and validation functions
Position robot_propose_move(const Grid *snapshot, const Robot *robot);
void simulation_validate_and_update(Grid *grid, Robot *robots, int nb_robots, const Position *proposals);

#endif // SIMULATION_H
