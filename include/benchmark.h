#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "common.h"

// Benchmark metrics structure
typedef struct {
    double *times;
    int repetitions;
    double mean_time;
    double std_dev;
    double speedup;
    double efficiency;
} BenchmarkResult;

// Run performance benchmarks for simulation, RLE OpenMP, and RLE MPI
void benchmark_run_all(void);

// Save benchmark results to CSV
void benchmark_save_csv(const char *filename, const char *mode_name, int workers, double mean_time, double speedup, double efficiency);

#endif // BENCHMARK_H
