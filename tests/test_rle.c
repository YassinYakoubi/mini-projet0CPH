#include "../include/common.h"
#include "../include/rle.h"
#include <assert.h>

int main(void) {
    printf("Running test_rle...\n");

    // Test data with runs exceeding 255
    size_t data_size = 300;
    uint8_t *data = (uint8_t*)malloc(data_size);
    for (size_t i = 0; i < data_size; i++) {
        data[i] = 42;
    }

    RLEBuffer *comp = rle_compress_seq(data, data_size);
    assert(comp->size >= 2); // Should be split due to 255 limit

    size_t dec_size = 0;
    uint8_t *dec_data = rle_decompress_seq(comp, &dec_size);

    assert(dec_size == data_size);
    assert(memcmp(data, dec_data, data_size) == 0);

    free(data);
    free(dec_data);
    rle_buffer_free(comp);

    printf("test_rle PASSED successfully.\n");
    return 0;
}
