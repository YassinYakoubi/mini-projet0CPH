#include "../include/simulation.h"
#include "../include/utils.h"

// Propose a move for a robot towards its target using deterministic fallback ordering
Position robot_propose_move(const Grid *snapshot, const Robot *robot) {
    if (robot->state == ROBOT_ARRIVE || robot->state == ROBOT_BLOQUE) {
        return robot->pos;
    }

    // If already at target, remain still
    if (robot->pos.x == robot->target.x && robot->pos.y == robot->target.y) {
        return robot->pos;
    }

    // Compute preferred directions towards target
    int dx = 0, dy = 0;
    if (robot->target.x > robot->pos.x) dx = 1;
    else if (robot->target.x < robot->pos.x) dx = -1;

    if (robot->target.y > robot->pos.y) dy = 1;
    else if (robot->target.y < robot->pos.y) dy = -1;

    // Deterministic priority order: try primary dx, dy, then alternatives (Up, Down, Left, Right, Still)
    Position candidates[5];
    int count = 0;

    // 1. Primary preferred move
    if (dx != 0 && dy != 0) {
        // Choose axis with larger distance or alternate, let's try dx first then dy
        candidates[count++] = (Position){robot->pos.x + dx, robot->pos.y};
        candidates[count++] = (Position){robot->pos.x, robot->pos.y + dy};
    } else if (dx != 0) {
        candidates[count++] = (Position){robot->pos.x + dx, robot->pos.y};
    } else if (dy != 0) {
        candidates[count++] = (Position){robot->pos.x, robot->pos.y + dy};
    }

    // 2. Fallback directions (Up, Down, Left, Right, Stay)
    Position neighbors[4] = {
        {robot->pos.x - 1, robot->pos.y}, // Up
        {robot->pos.x + 1, robot->pos.y}, // Down
        {robot->pos.x, robot->pos.y - 1}, // Left
        {robot->pos.x, robot->pos.y + 1}  // Right
    };

    for (int i = 0; i < 4; i++) {
        // Add if not already in candidates
        bool exists = false;
        for (int c = 0; c < count; c++) {
            if (candidates[c].x == neighbors[i].x && candidates[c].y == neighbors[i].y) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            candidates[count++] = neighbors[i];
        }
    }

    // Stay still as final fallback
    candidates[count++] = robot->pos;

    // Find first valid candidate (within grid bounds and not an obstacle)
    for (int i = 0; i < count; i++) {
        if (grid_is_valid_pos(snapshot, candidates[i])) {
            int cell_val = grid_get(snapshot, candidates[i].x, candidates[i].y);
            if (cell_val != -2) { // Not an obstacle
                return candidates[i];
            }
        }
    }

    return robot->pos;
}

// Validate proposals and update grid with repeated conflict resolution
void simulation_validate_and_update(Grid *grid, Robot *robots, int nb_robots, const Position *proposals) {
    (void)grid;
    Position *final_pos = (Position*)xmalloc(nb_robots * sizeof(Position));
    bool *active = (bool*)xmalloc(nb_robots * sizeof(bool));

    for (int i = 0; i < nb_robots; i++) {
        final_pos[i] = proposals[i];
        active[i] = (robots[i].state == ROBOT_EN_ROUTE);
    }

    // Repeated validation until stability
    bool stable = false;
    int max_iterations = 100;
    int iter = 0;

    while (!stable && iter < max_iterations) {
        stable = true;
        iter++;

        // Check rule 1: Destination conflicts (multiple robots proposing same destination -> lowest ID wins)
        for (int i = 0; i < nb_robots; i++) {
            if (!active[i]) continue;
            for (int j = i + 1; j < nb_robots; j++) {
                if (!active[j]) continue;

                if (final_pos[i].x == final_pos[j].x && final_pos[i].y == final_pos[j].y) {
                    // Conflict! Robot with smaller ID wins, other stays at current position
                    if (robots[i].id < robots[j].id) {
                        final_pos[j] = robots[j].pos;
                        active[j] = false; // Cancelled
                    } else {
                        final_pos[i] = robots[i].pos;
                        active[i] = false; // Cancelled
                    }
                    stable = false;
                }
            }
        }

        // Check rule 2: Forbidden swap (robot A moves to B's pos and B moves to A's pos -> robot with larger ID stays)
        for (int i = 0; i < nb_robots; i++) {
            for (int j = i + 1; j < nb_robots; j++) {
                if (final_pos[i].x == robots[j].pos.x && final_pos[i].y == robots[j].pos.y &&
                    final_pos[j].x == robots[i].pos.x && final_pos[j].y == robots[i].pos.y) {
                    // Swap detected! Robot with larger ID stays at its current pos
                    if (robots[i].id > robots[j].id) {
                        final_pos[i] = robots[i].pos;
                        active[i] = false;
                    } else {
                        final_pos[j] = robots[j].pos;
                        active[j] = false;
                    }
                    stable = false;
                }
            }
        }

        // Check rule 3: Occupied destination (robot enters cell occupied by another robot that does not leave)
        for (int i = 0; i < nb_robots; i++) {
            if (!active[i]) continue;
            // Check if final_pos[i] is occupied by robot j's initial pos, where robot j is not leaving that pos
            for (int j = 0; j < nb_robots; j++) {
                if (i == j) continue;
                if (final_pos[i].x == robots[j].pos.x && final_pos[i].y == robots[j].pos.y) {
                    // Robot j is at this cell initially. Does robot j leave this cell?
                    bool j_leaves = (final_pos[j].x != robots[j].pos.x || final_pos[j].y != robots[j].pos.y);
                    if (!j_leaves) {
                        // Robot j is staying! So robot i cannot enter.
                        final_pos[i] = robots[i].pos;
                        active[i] = false;
                        stable = false;
                    }
                }
            }
        }
    }

    // Synchronized update: update robot positions and grid
    for (int i = 0; i < nb_robots; i++) {
        if (robots[i].state == ROBOT_EN_ROUTE) {
            // Check if immobile
            if (final_pos[i].x == robots[i].pos.x && final_pos[i].y == robots[i].pos.y) {
                robots[i].immobility_count++;
            } else {
                robots[i].immobility_count = 0;
            }

            robots[i].pos = final_pos[i];

            // Check if arrived at target
            if (robots[i].pos.x == robots[i].target.x && robots[i].pos.y == robots[i].target.y) {
                robots[i].state = ROBOT_ARRIVE;
            }
        }
    }

    free(final_pos);
    free(active);
}

// Run sequential simulation
SimulationResult simulation_run_seq(const Config *config) {
    double start_time = get_time();

    Grid *grid = grid_create(config->n, config->nb_obstacles, config->graine);
    Robot *robots = (Robot*)xmalloc(config->nb_robots * sizeof(Robot));
    robots_init(robots, config->nb_robots, config->n, grid->cells, config->graine);

    int iterations_run = 0;
    for (int iter = 0; iter < config->nb_iterations; iter++) {
        iterations_run++;

        // Check if all robots have arrived or blocked
        bool all_done = true;
        for (int i = 0; i < config->nb_robots; i++) {
            if (robots[i].state == ROBOT_EN_ROUTE) {
                all_done = false;
                break;
            }
        }
        if (all_done) break;

        // Check immobility thresholds for blocked state
        for (int i = 0; i < config->nb_robots; i++) {
            if (robots[i].state == ROBOT_EN_ROUTE && robots[i].immobility_count >= config->seuil_blocage) {
                robots[i].state = ROBOT_BLOQUE;
            }
        }

        if (config->affichage && iter < 10) {
            printf("\n--- Iteration %d ---\n", iter);
            grid_print(grid, robots, config->nb_robots);
        }

        // Phase 1: Snapshot and proposal generation
        Grid *snapshot = grid_clone(grid);
        Position *proposals = (Position*)xmalloc(config->nb_robots * sizeof(Position));

        for (int i = 0; i < config->nb_robots; i++) {
            proposals[i] = robot_propose_move(snapshot, &robots[i]);
        }
        grid_free(snapshot);

        // Phase 2: Validation and synchronized update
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
