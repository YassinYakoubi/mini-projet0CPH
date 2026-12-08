#ifndef RLE_H
#define RLE_H

#include "common.h"

// RLE pair structure (value, repetition count max 255)
typedef struct {
    uint8_t value;
    uint8_t count;
} RLEPair;

// Compressed buffer structure
typedef struct {
    RLEPair *pairs;
    size_t size;    // Number of pairs
    size_t capacity;
} RLEBuffer;

// Sequential RLE compression
RLEBuffer* rle_compress_seq(const uint8_t *data, size_t data_size);

// Sequential RLE decompression
uint8_t* rle_decompress_seq(const RLEBuffer *compressed, size_t *out_size);

// Free RLE buffer
void rle_buffer_free(RLEBuffer *buffer);

// OpenMP block-based parallel RLE compression
RLEBuffer* rle_compress_openmp(const uint8_t *data, size_t data_size, int num_threads, size_t block_size);

// OpenMP parallel RLE decompression
uint8_t* rle_decompress_openmp(const RLEBuffer *compressed, size_t *out_size, int num_threads);

// MPI distributed RLE compression
RLEBuffer* rle_compress_mpi(const uint8_t *data, size_t data_size);

// MPI distributed RLE decompression
uint8_t* rle_decompress_mpi(const RLEBuffer *compressed, size_t *out_size);

#endif // RLE_H
