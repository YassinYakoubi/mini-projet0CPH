#include "../include/simulation.h"
#include "../include/utils.h"
#include <mpi.h>

// Run MPI robot simulation (bonus)
SimulationResult simulation_run_mpi(const Config *config) {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    double start_time = MPI_Wtime();

    Grid *grid = NULL;
    Robot *robots = NULL;
    if (rank == 0) {
        grid = grid_create(config->n, config->nb_obstacles, config->graine);
        robots = (Robot*)xmalloc(config->nb_robots * sizeof(Robot));
        robots_init(robots, config->nb_robots, config->n, grid->cells, config->graine);
    }

    int iterations_run = 0;
    for (int iter = 0; iter < config->nb_iterations; iter++) {
        iterations_run++;

        // Broadcast active robot states or sync
        // For simplicity in the bonus coordinator model: rank 0 coordinates proposals
        if (rank == 0) {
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

            Grid *snapshot = grid_clone(grid);
            Position *proposals = (Position*)xmalloc(config->nb_robots * sizeof(Position));
            for (int i = 0; i < config->nb_robots; i++) {
                proposals[i] = robot_propose_move(snapshot, &robots[i]);
            }
            grid_free(snapshot);

            simulation_validate_and_update(grid, robots, config->nb_robots, proposals);
            free(proposals);
        }

        // Broadcast termination signal or loop condition from rank 0
        int stop_flag = 0;
        if (rank == 0) {
            int all_done = 1;
            for (int i = 0; i < config->nb_robots; i++) {
                if (robots[i].state == ROBOT_EN_ROUTE) {
                    all_done = 0;
                    break;
                }
            }
            stop_flag = all_done;
        }
        MPI_Bcast(&stop_flag, 1, MPI_INT, 0, MPI_COMM_WORLD);
        if (stop_flag) break;
    }

    int arrived = 0, blocked = 0;
    if (rank == 0) {
        for (int i = 0; i < config->nb_robots; i++) {
            if (robots[i].state == ROBOT_ARRIVE) arrived++;
            else if (robots[i].state == ROBOT_BLOQUE) blocked++;
        }
        grid_free(grid);
        free(robots);
    }

    double end_time = MPI_Wtime();

    SimulationResult res;
    res.iterations_run = iterations_run;
    res.arrived_count = arrived;
    res.blocked_count = blocked;
    res.execution_time = end_time - start_time;
    return res;
}
