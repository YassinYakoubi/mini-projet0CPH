#include "../include/config.h"
#include "../include/utils.h"

// Load configuration parameters from file
int config_load(const char *filename, Config *config) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Warning: Could not open config file %s. Using default values.\n", filename);
        config->n = 20;
        config->nb_robots = 5;
        config->nb_iterations = 50;
        config->nb_obstacles = 15;
        config->seuil_blocage = 5;
        config->graine = 42;
        config->affichage = 1;
        return 0;
    }

    // Set default values initially
    config->n = 20;
    config->nb_robots = 5;
    config->nb_iterations = 50;
    config->nb_obstacles = 15;
    config->seuil_blocage = 5;
    config->graine = 42;
    config->affichage = 1;

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Skip comments and empty lines
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') continue;

        char key[64];
        int val;
        if (sscanf(line, "%63[^=]=%d", key, &val) == 2) {
            if (strcmp(key, "N") == 0) config->n = val;
            else if (strcmp(key, "NB_ROBOTS") == 0) config->nb_robots = val;
            else if (strcmp(key, "NB_ITERATIONS") == 0) config->nb_iterations = val;
            else if (strcmp(key, "NB_OBSTACLES") == 0) config->nb_obstacles = val;
            else if (strcmp(key, "SEUIL_BLOCAGE") == 0) config->seuil_blocage = val;
            else if (strcmp(key, "GRAINE") == 0) config->graine = (unsigned int)val;
            else if (strcmp(key, "AFFICHAGE") == 0) config->affichage = val;
        }
    }

    fclose(file);
    return 1;
}

// Print configuration parameters
void config_print(const Config *config) {
    printf("=== Configuration ===\n");
    printf("N = %d\n", config->n);
    printf("NB_ROBOTS = %d\n", config->nb_robots);
    printf("NB_ITERATIONS = %d\n", config->nb_iterations);
    printf("NB_OBSTACLES = %d\n", config->nb_obstacles);
    printf("SEUIL_BLOCAGE = %d\n", config->seuil_blocage);
    printf("GRAINE = %u\n", config->graine);
    printf("AFFICHAGE = %d\n", config->affichage);
    printf("=====================\n");
}
