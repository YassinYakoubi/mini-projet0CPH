#include "../include/benchmark.h"
#include "../include/config.h"
#include "../include/simulation.h"
#include "../include/rle.h"
#include "../include/pgm.h"
#include "../include/utils.h"
#include <sys/stat.h>

// Save benchmark results to CSV
void benchmark_save_csv(const char *filename, const char *mode_name, int workers, double mean_time, double speedup, double efficiency) {
    mkdir("results", 0777);
    FILE *f = fopen(filename, "a");
    if (!f) return;

    // Check if file is empty to write header
    fseek(f, 0, SEEK_END);
    if (ftell(f) == 0) {
        fprintf(f, "Mode,Workers,MeanTimeSec,Speedup,Efficiency\n");
    }

    fprintf(f, "%s,%d,%.6f,%.6f,%.6f\n", mode_name, workers, mean_time, speedup, efficiency);
    fclose(f);
}

// Run benchmarks across worker counts (1, 2, 4, 8)
void benchmark_run_all(void) {
    printf("\n=== Running Performance Benchmark Suite ===\n");

    Config config;
    config_load("data/config.txt", &config);
    config.affichage = 0; // Quiet mode for benchmarking

    int worker_counts[] = {1, 2, 4, 8};
    int num_workers_len = 4;

    // 1. Benchmark Sequential Simulation baseline
    double seq_sim_time = 0;
    {
        int reps = 5;
        double total = 0;
        for (int r = 0; r < reps; r++) {
            SimulationResult res = simulation_run_seq(&config);
            total += res.execution_time;
        }
        seq_sim_time = total / reps;
        printf("Simulation Sequential: Mean Time = %.6f s\n", seq_sim_time);
        benchmark_save_csv("results/benchmark_simulation.csv", "Sequential", 1, seq_sim_time, 1.0, 1.0);
    }

    // 2. Benchmark OpenMP Simulation
    for (int i = 0; i < num_workers_len; i++) {
        int workers = worker_counts[i];
        int reps = 5;
        double total = 0;
        for (int r = 0; r < reps; r++) {
            SimulationResult res = simulation_run_openmp(&config, workers);
            total += res.execution_time;
        }
        double mean = total / reps;
        double speedup = (mean > 0) ? (seq_sim_time / mean) : 0;
        double efficiency = speedup / workers;
        printf("Simulation OpenMP (%d workers): Mean Time = %.6f s, Speedup = %.2f, Efficiency = %.2f\n",
               workers, mean, speedup, efficiency);
        benchmark_save_csv("results/benchmark_simulation.csv", "OpenMP", workers, mean, speedup, efficiency);
    }

    // 3. Benchmark RLE OpenMP
    PGMImage *test_img = pgm_generate(2048, 2048, 42);
    size_t img_size = test_img->width * test_img->height;

    // Sequential RLE baseline
    double seq_rle_time = 0;
    RLEBuffer *seq_comp = NULL;
    {
        int reps = 5;
        double total = 0;
        for (int r = 0; r < reps; r++) {
            double st = get_time();
            seq_comp = rle_compress_seq(test_img->data, img_size);
            double et = get_time();
            total += (et - st);
            if (r < reps - 1) rle_buffer_free(seq_comp);
        }
        seq_rle_time = total / reps;
        printf("RLE Sequential: Mean Time = %.6f s\n", seq_rle_time);
        benchmark_save_csv("results/benchmark_rle.csv", "Sequential", 1, seq_rle_time, 1.0, 1.0);
    }

    for (int i = 0; i < num_workers_len; i++) {
        int workers = worker_counts[i];
        int reps = 5;
        double total = 0;
        RLEBuffer *par_comp = NULL;
        for (int r = 0; r < reps; r++) {
            double st = get_time();
            par_comp = rle_compress_openmp(test_img->data, img_size, workers, 4096);
            double et = get_time();
            total += (et - st);
            if (r < reps - 1) rle_buffer_free(par_comp);
        }
        double mean = total / reps;
        double speedup = (mean > 0) ? (seq_rle_time / mean) : 0;
        double efficiency = speedup / workers;
        printf("RLE OpenMP (%d workers): Mean Time = %.6f s, Speedup = %.2f, Efficiency = %.2f\n",
               workers, mean, speedup, efficiency);
        benchmark_save_csv("results/benchmark_rle.csv", "OpenMP", workers, mean, speedup, efficiency);

        // Verify correctness against sequential
        size_t dec_size = 0;
        uint8_t *dec_data = rle_decompress_seq(par_comp, &dec_size);
        if (dec_size != img_size || memcmp(dec_data, test_img->data, img_size) != 0) {
            fprintf(stderr, "ERROR: OpenMP RLE decompression mismatch!\n");
        }
        free(dec_data);
        rle_buffer_free(par_comp);
    }

    rle_buffer_free(seq_comp);
    pgm_free(test_img);
    printf("=== Benchmarking Complete. Results saved in results/ ===\n");
}
