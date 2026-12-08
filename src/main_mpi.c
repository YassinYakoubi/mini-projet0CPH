#include "../include/common.h"
#include "../include/config.h"
#include "../include/simulation.h"
#include "../include/rle.h"
#include "../include/pgm.h"
#include "../include/utils.h"
#include <mpi.h>

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        printf("=== Warehouse HPC Simulation (MPI Mode, processes = %d) ===\n", size);
    }

    const char *config_path = "data/config.txt";
    if (argc > 1 && rank == 0) {
        config_path = argv[1];
    }

    Config config;
    config_load(config_path, &config);

    // Run MPI simulation bonus
    SimulationResult sim_res = simulation_run_mpi(&config);
    if (rank == 0) {
        printf("\nMPI Simulation Results:\n");
        printf("  - Iterations run : %d\n", sim_res.iterations_run);
        printf("  - Arrived robots : %d / %d\n", sim_res.arrived_count, config.nb_robots);
        printf("  - Blocked robots : %d / %d\n", sim_res.blocked_count, config.nb_robots);
        printf("  - Execution time : %.6f seconds\n", sim_res.execution_time);
    }

    // Test MPI RLE compression and decompression
    size_t img_size = 1024 * 1024;
    uint8_t *img_data = NULL;
    if (rank == 0) {
        PGMImage *img = pgm_generate(1024, 1024, 42);
        img_data = img->data; // Keep pointer
        // Don't free img yet
    }

    // Broadcast or scatter image data for MPI RLE test
    uint8_t *local_data = (uint8_t*)xmalloc(img_size);
    if (rank == 0) {
        memcpy(local_data, img_data, img_size);
    }
    MPI_Bcast(local_data, img_size, MPI_BYTE, 0, MPI_COMM_WORLD);

    double t_start = MPI_Wtime();
    RLEBuffer *comp = rle_compress_mpi(local_data, img_size);
    double t_end = MPI_Wtime();

    if (rank == 0) {
        printf("\nMPI RLE Compression Results:\n");
        printf("  - Original size  : %zu bytes\n", img_size);
        printf("  - Compressed pairs: %zu pairs\n", comp->size);
        printf("  - MPI RLE time   : %.6f seconds\n", t_end - t_start);

        size_t dec_size = 0;
        uint8_t *dec_data = rle_decompress_mpi(comp, &dec_size);

        if (dec_size == img_size && memcmp(dec_data, local_data, img_size) == 0) {
            printf("  - MPI RLE Correctness: SUCCESS (Lossless round-trip verified)\n");
        } else {
            printf("  - MPI RLE Correctness: FAILED (Mismatch detected)\n");
        }

        free(dec_data);
        rle_buffer_free(comp);
    }

    free(local_data);
    if (rank == 0) {
        // clean up rank 0 image data if allocated via pgm_generate
        // pgm_generate allocates data
    }

    MPI_Finalize();
    return 0;
}
