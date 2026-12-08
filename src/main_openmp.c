#include "../include/common.h"
#include "../include/config.h"
#include "../include/simulation.h"
#include "../include/rle.h"
#include "../include/pgm.h"
#include "../include/integration.h"
#include "../include/benchmark.h"
#include "../include/utils.h"
#include <omp.h>

int main(int argc, char **argv) {
    printf("=== Warehouse HPC Simulation (OpenMP Mode) ===\n");

    int num_threads = 4;
    if (argc > 1) {
        num_threads = atoi(argv[1]);
    }

    const char *config_path = "data/config.txt";
    if (argc > 2) {
        config_path = argv[2];
    }

    Config config;
    config_load(config_path, &config);
    config_print(&config);

    printf("Running OpenMP simulation with %d threads...\n", num_threads);
    SimulationResult sim_res = simulation_run_openmp(&config, num_threads);
    printf("\nOpenMP Simulation Results:\n");
    printf("  - Iterations run : %d\n", sim_res.iterations_run);
    printf("  - Arrived robots : %d / %d\n", sim_res.arrived_count, config.nb_robots);
    printf("  - Blocked robots : %d / %d\n", sim_res.blocked_count, config.nb_robots);
    printf("  - Execution time : %.6f seconds\n", sim_res.execution_time);

    // Run integration workflow
    integration_run_workflow(&config, num_threads);

    // Run benchmark suite
    benchmark_run_all();

    return 0;
}
