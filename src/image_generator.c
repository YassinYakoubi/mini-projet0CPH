#include "../include/pgm.h"
#include "../include/utils.h"

// Generate deterministic image with uniform regions and variable run lengths
PGMImage* pgm_generate(int width, int height, unsigned int seed) {
    PGMImage *img = pgm_create(width, height, 255, "P5");
    srand(seed);

    size_t total_pixels = width * height;
    size_t idx = 0;

    while (idx < total_pixels) {
        uint8_t val = (uint8_t)(rand() % 256);
        // Random run length between 1 and 400 (exceeding 255 to test chunking)
        int run_len = 1 + (rand() % 400);
        if (idx + run_len > total_pixels) {
            run_len = total_pixels - idx;
        }

        for (int i = 0; i < run_len; i++) {
            img->data[idx++] = val;
        }
    }

    return img;
}
