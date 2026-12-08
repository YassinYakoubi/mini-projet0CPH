#include "../include/common.h"
#include "../include/pgm.h"
#include <assert.h>

int main(void) {
    printf("Running test_pgm...\n");

    PGMImage *img = pgm_generate(100, 100, 42);
    int write_res = pgm_write("results/test_sample.pgm", img);
    assert(write_res == 1);

    PGMImage *read_img = pgm_read("results/test_sample.pgm");
    assert(read_img->width == 100);
    assert(read_img->height == 100);
    assert(read_img->max_val == 255);
    assert(memcmp(img->data, read_img->data, 100 * 100) == 0);

    pgm_free(img);
    pgm_free(read_img);

    printf("test_pgm PASSED successfully.\n");
    return 0;
}
