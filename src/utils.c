#include "../include/utils.h"
#include <sys/time.h>

// Allocate memory safely with error checking
void* xmalloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr && size > 0) {
        error_exit("Memory allocation failed (malloc)");
    }
    return ptr;
}

// Allocate zero-initialized memory safely
void* xcalloc(size_t num, size_t size) {
    void *ptr = calloc(num, size);
    if (!ptr && num > 0 && size > 0) {
        error_exit("Memory allocation failed (calloc)");
    }
    return ptr;
}

// Reallocate memory safely
void* xrealloc(void *ptr, size_t size) {
    void *new_ptr = realloc(ptr, size);
    if (!new_ptr && size > 0) {
        error_exit("Memory reallocation failed (realloc)");
    }
    return new_ptr;
}

// Get high-resolution wall-clock time in seconds
double get_time(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec * 1e-6;
}

// Print error message and exit
void error_exit(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(EXIT_FAILURE);
}
