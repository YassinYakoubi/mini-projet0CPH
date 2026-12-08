#include "../include/pgm.h"
#include "../include/utils.h"
#include <ctype.h>

// Allocate PGM image
PGMImage* pgm_create(int width, int height, int max_val, const char *format) {
    PGMImage *img = (PGMImage*)xmalloc(sizeof(PGMImage));
    img->width = width;
    img->height = height;
    img->max_val = max_val;
    strncpy(img->format, format, 2);
    img->format[2] = '\0';
    img->data = (uint8_t*)xmalloc(width * height * sizeof(uint8_t));
    return img;
}

// Free PGM image
void pgm_free(PGMImage *img) {
    if (img) {
        free(img->data);
        free(img);
    }
}

// Helper to skip whitespace and comments in PGM stream
static void pgm_skip_comments(FILE *f) {
    int ch;
    while ((ch = fgetc(f)) != EOF) {
        if (ch == '#') {
            while ((ch = fgetc(f)) != EOF && ch != '\n');
        } else if (!isspace(ch)) {
            ungetc(ch, f);
            break;
        }
    }
}

// Read PGM image from file (P2 or P5)
PGMImage* pgm_read(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        error_exit("Could not open PGM file for reading");
    }

    char format[3];
    if (fscanf(f, "%2s", format) != 1) {
        error_exit("Invalid PGM format header");
    }

    pgm_skip_comments(f);
    int width, height, max_val;
    if (fscanf(f, "%d %d", &width, &height) != 2) {
        error_exit("Invalid PGM dimensions");
    }

    pgm_skip_comments(f);
    if (fscanf(f, "%d", &max_val) != 1) {
        error_exit("Invalid PGM max value");
    }

    // Consume single whitespace after max_val
    fgetc(f);

    PGMImage *img = pgm_create(width, height, max_val, format);

    if (strcmp(format, "P5") == 0) {
        size_t read_bytes = fread(img->data, 1, width * height, f);
        if (read_bytes != (size_t)(width * height)) {
            error_exit("Truncated P5 PGM binary data");
        }
    } else if (strcmp(format, "P2") == 0) {
        for (int i = 0; i < width * height; i++) {
            int val;
            if (fscanf(f, "%d", &val) != 1) {
                error_exit("Truncated P2 PGM ASCII data");
            }
            img->data[i] = (uint8_t)val;
        }
    } else {
        error_exit("Unsupported PGM format (only P2 and P5 supported)");
    }

    fclose(f);
    return img;
}

// Write PGM image to file
int pgm_write(const char *filename, const PGMImage *img) {
    FILE *f = fopen(filename, "wb");
    if (!f) return 0;

    fprintf(f, "%s\n", img->format);
    fprintf(f, "# Created by HPC Warehouse Project\n");
    fprintf(f, "%d %d\n", img->width, img->height);
    fprintf(f, "%d\n", img->max_val);

    if (strcmp(img->format, "P5") == 0) {
        fwrite(img->data, 1, img->width * img->height, f);
    } else if (strcmp(img->format, "P2") == 0) {
        for (int i = 0; i < img->width * img->height; i++) {
            fprintf(f, "%d ", img->data[i]);
            if ((i + 1) % 20 == 0) fprintf(f, "\n");
        }
        fprintf(f, "\n");
    }

    fclose(f);
    return 1;
}
