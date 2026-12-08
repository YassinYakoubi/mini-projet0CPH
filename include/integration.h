#ifndef INTEGRATION_H
#define INTEGRATION_H

#include "common.h"
#include "config.h"
#include "robot.h"

// Integration result for robot arrival and compression
typedef struct {
    int robot_id;
    int arrival_iteration;
    size_t original_size;
    size_t compressed_size;
    double duration_ms;
} RobotArrivalRecord;

// Run integration workflow comparing static and dynamic OpenMP scheduling
void integration_run_workflow(const Config *config, int num_threads);

#endif // INTEGRATION_H
