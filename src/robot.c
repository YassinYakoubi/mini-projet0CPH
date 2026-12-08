#include "../include/robot.h"
#include "../include/grid.h"
#include "../include/utils.h"

// Initialize robots with distinct start and target positions avoiding obstacles
void robots_init(Robot *robots, int nb_robots, int n, const int *grid_cells, unsigned int seed) {
    srand(seed + 1000); // Separate seed offset for robots

    // Temporary grid for placement check
    Grid temp_grid;
    temp_grid.n = n;
    temp_grid.cells = (int*)grid_cells;

    for (int i = 0; i < nb_robots; i++) {
        robots[i].id = i;
        robots[i].state = ROBOT_EN_ROUTE;
        robots[i].immobility_count = 0;
        robots[i].has_processed_arrival = false;

        // Find valid unique start position
        Position start;
        while (1) {
            start.x = rand() % n;
            start.y = rand() % n;
            if (grid_get(&temp_grid, start.x, start.y) == -1) {
                // Check if already occupied by another robot
                bool occupied = false;
                for (int j = 0; j < i; j++) {
                    if (robots[j].pos.x == start.x && robots[j].pos.y == start.y) {
                        occupied = true;
                        break;
                    }
                }
                if (!occupied) break;
            }
        }
        robots[i].pos = start;

        // Find valid unique target position
        Position target;
        while (1) {
            target.x = rand() % n;
            target.y = rand() % n;
            if (grid_get(&temp_grid, target.x, target.y) == -1) {
                // Check if target equals start or another robot's target
                if (target.x == start.x && target.y == start.y) continue;
                bool occupied = false;
                for (int j = 0; j < i; j++) {
                    if (robots[j].target.x == target.x && robots[j].target.y == target.y) {
                        occupied = true;
                        break;
                    }
                }
                if (!occupied) break;
            }
        }
        robots[i].target = target;
    }
}

// Print robot statuses
void robots_print(const Robot *robots, int nb_robots) {
    printf("--- Robots Status ---\n");
    for (int i = 0; i < nb_robots; i++) {
        const char *state_str = "EN_ROUTE";
        if (robots[i].state == ROBOT_ARRIVE) state_str = "ARRIVE";
        else if (robots[i].state == ROBOT_BLOQUE) state_str = "BLOQUE";

        printf("Robot %d: Pos=(%d,%d) Target=(%d,%d) State=%s Immobility=%d\n",
               robots[i].id, robots[i].pos.x, robots[i].pos.y,
               robots[i].target.x, robots[i].target.y,
               state_str, robots[i].immobility_count);
    }
    printf("---------------------\n");
}
