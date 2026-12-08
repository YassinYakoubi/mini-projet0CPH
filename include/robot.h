#ifndef ROBOT_H
#define ROBOT_H

#include "common.h"

// Robot structure holding ID, position, target, state, and metrics
typedef struct {
    int id;
    Position pos;
    Position target;
    RobotState state;
    int immobility_count;
    bool has_processed_arrival;
} Robot;

// Initialize robots with distinct start and target positions avoiding obstacles
void robots_init(Robot *robots, int nb_robots, int n, const int *grid, unsigned int seed);

// Print robot statuses
void robots_print(const Robot *robots, int nb_robots);

#endif // ROBOT_H
