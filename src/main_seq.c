#include "../include/common.h"
#include "../include/config.h"
#include "../include/simulation.h"
#include "../include/rle.h"
#include "../include/pgm.h"
#include "../include/utils.h"

int main(int argc, char **argv) {
    printf("=== Warehouse HPC Simulation (Sequential Mode) ===\n");

    const char *config_path = "data/config.txt";
    if (argc > 1) {
        config_path = argv[1];
    }

    Config config;
    config_load(config_path, &config);
    config_print(&config);

    // Run sequential simulation
    SimulationResult sim_res = simulation_run_seq(&config);
    printf("\nSequential Simulation Results:\n");
    printf("  - Iterations run : %d\n", sim_res.iterations_run);
    printf("  - Arrived robots : %d / %d\n", sim_res.arrived_count, config.nb_robots);
    printf("  - Blocked robots : %d / %d\n", sim_res.blocked_count, config.nb_robots);
    printf("  - Execution time : %.6f seconds\n", sim_res.execution_time);

    // Test PGM and RLE sequential
    printf("\nTesting Sequential PGM & RLE:\n");
    PGMImage *img = pgm_generate(512, 512, config.graine);
    pgm_write("results/test_output.pgm", img);

    size_t img_size = img->width * img->height;
    double t_start = get_time();
    RLEBuffer *comp = rle_compress_seq(img->data, img_size);
    double t_end = get_time();

    printf("  - Original image size  : %zu bytes\n", img_size);
    printf("  - Compressed pairs     : %zu pairs\n", comp->size);
    printf("  - Compression time     : %.6f seconds\n", t_end - t_start);

    size_t dec_size = 0;
    uint8_t *dec_data = rle_decompress_seq(comp, &dec_size);

    if (dec_size == img_size && memcmp(dec_data, img->data, img_size) == 0) {
        printf("  - RLE Correctness      : SUCCESS (Lossless round-trip verified)\n");
    } else {
        printf("  - RLE Correctness      : FAILED (Mismatch detected)\n");
    }

    free(dec_data);
    rle_buffer_free(comp);
    pgm_free(img);

    return 0;
}
