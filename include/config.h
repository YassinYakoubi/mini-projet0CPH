#ifndef CONFIG_H
#define CONFIG_H

#include "common.h"

// Configuration structure for warehouse simulation and RLE
typedef struct {
    int n;             // Grid dimension N x N
    int nb_robots;     // Number of robots
    int nb_iterations; // Maximum simulation iterations
    int nb_obstacles;  // Number of obstacles
    int seuil_blocage; // Immobility threshold for blocked state
    unsigned int graine; // Random seed
    int affichage;     // Display flag (1: print grid, 0: quiet)
} Config;

// Load configuration from file
int config_load(const char *filename, Config *config);

// Print configuration parameters
void config_print(const Config *config);

#endif // CONFIG_H
