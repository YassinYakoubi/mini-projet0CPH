#ifndef PGM_H
#define PGM_H

#include "common.h"

// PGM Image structure supporting P2 (ASCII) and P5 (Binary)
typedef struct {
    int width;
    int height;
    int max_val;
    char format[3]; // "P2" or "P5"
    uint8_t *data;  // Pixel buffer of size width * height
} PGMImage;

// Allocate PGM image
PGMImage* pgm_create(int width, int height, int max_val, const char *format);

// Free PGM image
void pgm_free(PGMImage *img);

// Read PGM image from file (P2 or P5)
PGMImage* pgm_read(const char *filename);

// Write PGM image to file
int pgm_write(const char *filename, const PGMImage *img);

// Generate deterministic image based on seed and dimensions
PGMImage* pgm_generate(int width, int height, unsigned int seed);

#endif // PGM_H
