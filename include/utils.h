#ifndef UTILS_H
#define UTILS_H

#include "common.h"

// Safe memory allocation helpers with error checking
void* xmalloc(size_t size);
void* xcalloc(size_t num, size_t size);
void* xrealloc(void *ptr, size_t size);

// Get current high-resolution timestamp (supports sequential/OpenMP/MPI timing wrappers)
double get_time(void);

// Error logging helper
void error_exit(const char *msg);

#endif // UTILS_H
