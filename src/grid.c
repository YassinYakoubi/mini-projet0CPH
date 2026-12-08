#include "../include/grid.h"
#include "../include/robot.h"
#include "../include/utils.h"

// Allocate and initialize grid with obstacles using deterministic random seed
Grid* grid_create(int n, int nb_obstacles, unsigned int seed) {
    Grid *grid = (Grid*)xmalloc(sizeof(Grid));
    grid->n = n;
    grid->cells = (int*)xcalloc(n * n, sizeof(int));

    // Initialize all cells to empty (-1)
    for (int i = 0; i < n * n; i++) {
        grid->cells[i] = -1;
    }

    // Place obstacles deterministically
    srand(seed);
    int placed = 0;
    while (placed < nb_obstacles) {
        int x = rand() % n;
        int y = rand() % n;
        if (grid_get(grid, x, y) == -1) {
            grid_set(grid, x, y, -2); // -2 represents fixed obstacle
            placed++;
        }
    }

    return grid;
}

// Free grid memory
void grid_free(Grid *grid) {
    if (grid) {
        free(grid->cells);
        free(grid);
    }
}

// Create a copy of the grid for read-only snapshots
Grid* grid_clone(const Grid *src) {
    Grid *clone = (Grid*)xmalloc(sizeof(Grid));
    clone->n = src->n;
    clone->cells = (int*)xmalloc(src->n * src->n * sizeof(int));
    memcpy(clone->cells, src->cells, src->n * src->n * sizeof(int));
    return clone;
}

// Check if position is within grid bounds
bool grid_is_valid_pos(const Grid *grid, Position pos) {
    return (pos.x >= 0 && pos.x < grid->n && pos.y >= 0 && pos.y < grid->n);
}

// Get cell value at (x, y)
int grid_get(const Grid *grid, int x, int y) {
    if (!grid_is_valid_pos(grid, (Position){x, y})) return -2; // Treat out of bounds as obstacle
    return grid->cells[x * grid->n + y];
}

// Set cell value at (x, y)
void grid_set(Grid *grid, int x, int y, int val) {
    if (grid_is_valid_pos(grid, (Position){x, y})) {
        grid->cells[x * grid->n + y] = val;
    }
}

// Print grid ASCII representation
void grid_print(const Grid *grid, const Robot *robots, int nb_robots) {
    int n = grid->n;
    // Create temporary display matrix (-1: empty, -2: obstacle, robot_id: robot)
    int *display = (int*)xmalloc(n * n * sizeof(int));
    for (int i = 0; i < n * n; i++) {
        display[i] = grid->cells[i];
    }

    // Mark robot positions
    if (robots) {
        for (int i = 0; i < nb_robots; i++) {
            if (robots[i].state != ROBOT_ARRIVE) {
                display[robots[i].pos.x * n + robots[i].pos.y] = 100 + robots[i].id;
            }
        }
    }

    printf("   +");
    for (int y = 0; y < n; y++) printf("---");
    printf("+\n");

    for (int x = 0; x < n; x++) {
        printf("%2d |", x);
        for (int y = 0; y < n; y++) {
            int val = display[x * n + y];
            if (val == -1) printf(" . ");
            else if (val == -2) printf(" # ");
            else if (val >= 100) printf("R%-2d", val - 100);
            else printf(" %2d", val);
        }
        printf("|\n");
    }

    printf("   +");
    for (int y = 0; y < n; y++) printf("---");
    printf("+\n");

    free(display);
}
