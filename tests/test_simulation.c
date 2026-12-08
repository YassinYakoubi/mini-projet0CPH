#include "../include/common.h"
#include "../include/config.h"
#include "../include/grid.h"
#include "../include/robot.h"
#include "../include/simulation.h"
#include <assert.h>

int main(void) {
    printf("Running test_simulation...\n");

    Config config = {
        .n = 10,
        .nb_robots = 3,
        .nb_iterations = 20,
        .nb_obstacles = 5,
        .seuil_blocage = 5,
        .graine = 42,
        .affichage = 0
    };

    SimulationResult res = simulation_run_seq(&config);
    assert(res.iterations_run > 0);
    assert(res.arrived_count + res.blocked_count <= config.nb_robots);

    printf("test_simulation PASSED successfully.\n");
    return 0;
}
