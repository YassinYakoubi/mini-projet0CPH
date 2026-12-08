#include "../include/rle.h"
#include "../include/utils.h"

// Compress pixel stream using RLE (max count 255 per pair)
RLEBuffer* rle_compress_seq(const uint8_t *data, size_t data_size) {
    if (data_size == 0) {
        RLEBuffer *buf = (RLEBuffer*)xmalloc(sizeof(RLEBuffer));
        buf->pairs = NULL;
        buf->size = 0;
        buf->capacity = 0;
        return buf;
    }

    size_t capacity = data_size / 2 + 10;
    RLEBuffer *buf = (RLEBuffer*)xmalloc(sizeof(RLEBuffer));
    buf->pairs = (RLEPair*)xmalloc(capacity * sizeof(RLEPair));
    buf->size = 0;
    buf->capacity = capacity;

    uint8_t curr_val = data[0];
    uint8_t curr_count = 1;

    for (size_t i = 1; i < data_size; i++) {
        if (data[i] == curr_val && curr_count < 255) {
            curr_count++;
        } else {
            if (buf->size >= buf->capacity) {
                buf->capacity *= 2;
                buf->pairs = (RLEPair*)xrealloc(buf->pairs, buf->capacity * sizeof(RLEPair));
            }
            buf->pairs[buf->size++] = (RLEPair){curr_val, curr_count};
            curr_val = data[i];
            curr_count = 1;
        }
    }
    // Push final pair
    if (buf->size >= buf->capacity) {
        buf->capacity += 1;
        buf->pairs = (RLEPair*)xrealloc(buf->pairs, buf->capacity * sizeof(RLEPair));
    }
    buf->pairs[buf->size++] = (RLEPair){curr_val, curr_count};

    return buf;
}

// Decompress RLE buffer back to raw pixel stream
uint8_t* rle_decompress_seq(const RLEBuffer *compressed, size_t *out_size) {
    // Calculate total decompressed size
    size_t total_size = 0;
    for (size_t i = 0; i < compressed->size; i++) {
        total_size += compressed->pairs[i].count;
    }

    uint8_t *data = (uint8_t*)xmalloc(total_size * sizeof(uint8_t));
    size_t idx = 0;

    for (size_t i = 0; i < compressed->size; i++) {
        uint8_t val = compressed->pairs[i].value;
        uint8_t count = compressed->pairs[i].count;
        for (int c = 0; c < count; c++) {
            data[idx++] = val;
        }
    }

    *out_size = total_size;
    return data;
}

// Free RLE buffer
void rle_buffer_free(RLEBuffer *buffer) {
    if (buffer) {
        free(buffer->pairs);
        free(buffer);
    }
}
