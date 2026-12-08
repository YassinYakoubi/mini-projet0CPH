#include "../include/simulation.h"
#include "../include/utils.h"
#include <omp.h>

// Run OpenMP robot simulation
SimulationResult simulation_run_openmp(const Config *config, int num_threads) {
    double start_time = get_time();

    omp_set_num_threads(num_threads);

    Grid *grid = grid_create(config->n, config->nb_obstacles, config->graine);
    Robot *robots = (Robot*)xmalloc(config->nb_robots * sizeof(Robot));
    robots_init(robots, config->nb_robots, config->n, grid->cells, config->graine);

    int iterations_run = 0;
    for (int iter = 0; iter < config->nb_iterations; iter++) {
        iterations_run++;

        bool all_done = true;
        for (int i = 0; i < config->nb_robots; i++) {
            if (robots[i].state == ROBOT_EN_ROUTE) {
                all_done = false;
                break;
            }
        }
        if (all_done) break;

        for (int i = 0; i < config->nb_robots; i++) {
            if (robots[i].state == ROBOT_EN_ROUTE && robots[i].immobility_count >= config->seuil_blocage) {
                robots[i].state = ROBOT_BLOQUE;
            }
        }

        // Phase 1: Snapshot and parallel proposal generation using OpenMP
        Grid *snapshot = grid_clone(grid);
        Position *proposals = (Position*)xmalloc(config->nb_robots * sizeof(Position));

        #pragma omp parallel for schedule(static)
        for (int i = 0; i < config->nb_robots; i++) {
            proposals[i] = robot_propose_move(snapshot, &robots[i]);
        }
        grid_free(snapshot);

        // Phase 2: Sequential validation and synchronized grid update
        simulation_validate_and_update(grid, robots, config->nb_robots, proposals);
        free(proposals);
    }

    int arrived = 0, blocked = 0;
    for (int i = 0; i < config->nb_robots; i++) {
        if (robots[i].state == ROBOT_ARRIVE) arrived++;
        else if (robots[i].state == ROBOT_BLOQUE) blocked++;
    }

    double end_time = get_time();

    grid_free(grid);
    free(robots);

    SimulationResult res;
    res.iterations_run = iterations_run;
    res.arrived_count = arrived;
    res.blocked_count = blocked;
    res.execution_time = end_time - start_time;
    return res;
}
