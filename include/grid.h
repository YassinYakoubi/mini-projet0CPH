#ifndef GRID_H
#define GRID_H

#include "common.h"
#include "robot.h"

// Grid structure representing the warehouse
typedef struct {
    int n;
    int *cells; // 1D array of size N x N representing cell types or robot IDs (-1 for empty/obstacle, or robot id)
} Grid;

// Allocate and initialize grid with obstacles
Grid* grid_create(int n, int nb_obstacles, unsigned int seed);

// Free grid memory
void grid_free(Grid *grid);

// Create a copy of the grid for read-only snapshots
Grid* grid_clone(const Grid *src);

// Check if position is within bounds
bool grid_is_valid_pos(const Grid *grid, Position pos);

// Get cell value at (x, y)
int grid_get(const Grid *grid, int x, int y);

// Set cell value at (x, y)
void grid_set(Grid *grid, int x, int y, int val);

// Print grid ASCII representation
void grid_print(const Grid *grid, const Robot *robots, int nb_robots);

#endif // GRID_H
