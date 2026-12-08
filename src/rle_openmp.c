#include "../include/rle.h"
#include "../include/utils.h"
#include <omp.h>

// OpenMP block-based parallel RLE compression
RLEBuffer* rle_compress_openmp(const uint8_t *data, size_t data_size, int num_threads, size_t block_size) {
    if (data_size == 0) {
        RLEBuffer *buf = (RLEBuffer*)xmalloc(sizeof(RLEBuffer));
        buf->pairs = NULL;
        buf->size = 0;
        buf->capacity = 0;
        return buf;
    }

    omp_set_num_threads(num_threads);

    size_t num_blocks = (data_size + block_size - 1) / block_size;
    RLEBuffer **block_buffers = (RLEBuffer**)xmalloc(num_blocks * sizeof(RLEBuffer*));

    #pragma omp parallel for schedule(dynamic)
    for (size_t b = 0; b < num_blocks; b++) {
        size_t start = b * block_size;
        size_t end = (start + block_size < data_size) ? start + block_size : data_size;
        block_buffers[b] = rle_compress_seq(data + start, end - start);
    }

    // Calculate total pairs after compression and boundary merging
    size_t total_pairs = 0;
    for (size_t b = 0; b < num_blocks; b++) {
        total_pairs += block_buffers[b]->size;
    }

    RLEBuffer *result = (RLEBuffer*)xmalloc(sizeof(RLEBuffer));
    result->pairs = (RLEPair*)xmalloc(total_pairs * sizeof(RLEPair));
    result->size = 0;
    result->capacity = total_pairs;

    // Concatenate and merge boundary runs if adjacent pairs have same value and combined count <= 255
    for (size_t b = 0; b < num_blocks; b++) {
        RLEBuffer *bb = block_buffers[b];
        for (size_t i = 0; i < bb->size; i++) {
            if (result->size > 0 &&
                result->pairs[result->size - 1].value == bb->pairs[i].value &&
                (int)result->pairs[result->size - 1].count + (int)bb->pairs[i].count <= 255) {
                result->pairs[result->size - 1].count += bb->pairs[i].count;
            } else {
                result->pairs[result->size++] = bb->pairs[i];
            }
        }
        rle_buffer_free(bb);
    }

    free(block_buffers);
    return result;
}

// OpenMP parallel decompression
uint8_t* rle_decompress_openmp(const RLEBuffer *compressed, size_t *out_size, int num_threads) {
    (void)num_threads;
    // Decompression can also be parallelized or performed sequentially with OpenMP helper
    return rle_decompress_seq(compressed, out_size);
}
