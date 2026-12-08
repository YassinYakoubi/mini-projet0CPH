#include "../include/integration.h"
#include "../include/grid.h"
#include "../include/simulation.h"
#include "../include/pgm.h"
#include "../include/rle.h"
#include "../include/utils.h"
#include <omp.h>

// Run integration workflow comparing static and dynamic scheduling
void integration_run_workflow(const Config *config, int num_threads) {
    printf("\n=== Integration Workflow: Robot Arrivals & Image Compression ===\n");
    omp_set_num_threads(num_threads);

    // Simulate to collect arrivals
    Grid *grid = grid_create(config->n, config->nb_obstacles, config->graine);
    Robot *robots = (Robot*)xmalloc(config->nb_robots * sizeof(Robot));
    robots_init(robots, config->nb_robots, config->n, grid->cells, config->graine);

    // Track arrival iterations
    int *arrival_iters = (int*)xmalloc(config->nb_robots * sizeof(int));
    for (int i = 0; i < config->nb_robots; i++) arrival_iters[i] = -1;

    for (int iter = 0; iter < config->nb_iterations; iter++) {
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

        for (int i = 0; i < config->nb_robots; i++) {
            if (robots[i].state == ROBOT_ARRIVE && arrival_iters[i] == -1) {
                arrival_iters[i] = iter;
            }
        }
    }

    // Count how many arrived
    int arrived_total = 0;
    for (int i = 0; i < config->nb_robots; i++) {
        if (arrival_iters[i] != -1) arrived_total++;
    }

    printf("Total robots arrived: %d / %d\n", arrived_total, config->nb_robots);

    if (arrived_total > 0) {
        // Prepare workload of arrived robots
        int *arrived_ids = (int*)xmalloc(arrived_total * sizeof(int));
        int idx = 0;
        for (int i = 0; i < config->nb_robots; i++) {
            if (arrival_iters[i] != -1) {
                arrived_ids[idx++] = i;
            }
        }

        // Test schedule(static)
        double t_start_static = get_time();
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < arrived_total; i++) {
            int rid = arrived_ids[i];
            unsigned int img_seed = config->graine + rid * 77;
            PGMImage *img = pgm_generate(256, 256, img_seed);
            RLEBuffer *comp = rle_compress_seq(img->data, img->width * img->height);
            rle_buffer_free(comp);
            pgm_free(img);
        }
        double t_end_static = get_time();
        double time_static = t_end_static - t_start_static;

        // Test schedule(dynamic)
        double t_start_dynamic = get_time();
        #pragma omp parallel for schedule(dynamic, 1)
        for (int i = 0; i < arrived_total; i++) {
            int rid = arrived_ids[i];
            unsigned int img_seed = config->graine + rid * 77;
            PGMImage *img = pgm_generate(256, 256, img_seed);
            RLEBuffer *comp = rle_compress_seq(img->data, img->width * img->height);
            rle_buffer_free(comp);
            pgm_free(img);
        }
        double t_end_dynamic = get_time();
        double time_dynamic = t_end_dynamic - t_start_dynamic;

        printf("Scheduling comparison (%d threads, %d arrived robots):\n", num_threads, arrived_total);
        printf("  - OpenMP schedule(static)  : %.4f seconds\n", time_static);
        printf("  - OpenMP schedule(dynamic) : %.4f seconds\n", time_dynamic);

        free(arrived_ids);
    }

    free(arrival_iters);
    grid_free(grid);
    free(robots);
    printf("===============================================================\n");
}
