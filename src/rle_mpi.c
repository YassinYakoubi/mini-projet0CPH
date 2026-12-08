#include "../include/rle.h"
#include "../include/utils.h"
#include <mpi.h>

// MPI distributed RLE compression
RLEBuffer* rle_compress_mpi(const uint8_t *data, size_t data_size) {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // If only 1 process or MPI not active, fall back to sequential
    if (size <= 1) {
        return rle_compress_seq(data, data_size);
    }

    // Broadcast total size
    size_t total_size = data_size;
    MPI_Bcast(&total_size, sizeof(size_t), MPI_BYTE, 0, MPI_COMM_WORLD);

    // Divide data among processes
    size_t chunk_size = total_size / size;
    size_t remainder = total_size % size;

    size_t local_size = chunk_size + (rank == size - 1 ? remainder : 0);
    uint8_t *local_data = (uint8_t*)xmalloc(local_size > 0 ? local_size : 1);

    // Distribute chunks using MPI_Scatterv or point-to-point / Scatter
    int *sendcounts = NULL;
    int *displs = NULL;
    if (rank == 0) {
        sendcounts = (int*)xmalloc(size * sizeof(int));
        displs = (int*)xmalloc(size * sizeof(int));
        size_t current_displ = 0;
        for (int i = 0; i < size; i++) {
            size_t sz = chunk_size + (i == size - 1 ? remainder : 0);
            sendcounts[i] = (int)sz;
            displs[i] = (int)current_displ;
            current_displ += sz;
        }
    }

    int local_sendcount = (int)local_size;
    MPI_Scatterv(data, sendcounts, displs, MPI_BYTE, local_data, local_sendcount, MPI_BYTE, 0, MPI_COMM_WORLD);

    // Compress locally
    RLEBuffer *local_compressed = rle_compress_seq(local_data, local_size);

    // Gather variable-sized compressed results
    int local_pairs_count = (int)local_compressed->size;
    int *recv_counts = NULL;
    if (rank == 0) {
        recv_counts = (int*)xmalloc(size * sizeof(int));
    }

    MPI_Gather(&local_pairs_count, 1, MPI_INT, recv_counts, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int *displacements = NULL;
    int total_pairs = 0;
    if (rank == 0) {
        displacements = (int*)xmalloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            displacements[i] = total_pairs;
            total_pairs += recv_counts[i];
        }
    }

    // Broadcast total pairs to allocate global buffer
    MPI_Bcast(&total_pairs, 1, MPI_INT, 0, MPI_COMM_WORLD);

    RLEPair *global_pairs = (RLEPair*)xmalloc((total_pairs > 0 ? total_pairs : 1) * sizeof(RLEPair));

    // Convert RLEPair to byte buffer for MPI_Gatherv
    size_t local_bytes = local_compressed->size * sizeof(RLEPair);
    int *recv_byte_counts = NULL;
    int *byte_displs = NULL;
    if (rank == 0) {
        recv_byte_counts = (int*)xmalloc(size * sizeof(int));
        byte_displs = (int*)xmalloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            recv_byte_counts[i] = recv_counts[i] * sizeof(RLEPair);
            byte_displs[i] = displacements[i] * sizeof(RLEPair);
        }
    }

    int local_byte_count = (int)local_bytes;
    MPI_Gatherv(local_compressed->pairs, local_byte_count, MPI_BYTE,
                global_pairs, recv_byte_counts, byte_displs, MPI_BYTE, 0, MPI_COMM_WORLD);

    RLEBuffer *result = NULL;
    if (rank == 0) {
        result = (RLEBuffer*)xmalloc(sizeof(RLEBuffer));
        result->pairs = global_pairs;
        result->size = total_pairs;
        result->capacity = total_pairs;

        free(sendcounts);
        free(displs);
        free(recv_counts);
        free(displacements);
        free(recv_byte_counts);
        free(byte_displs);
    } else {
        free(global_pairs);
    }

    free(local_data);
    rle_buffer_free(local_compressed);

    return result;
}

// MPI distributed decompression
uint8_t* rle_decompress_mpi(const RLEBuffer *compressed, size_t *out_size) {
    return rle_decompress_seq(compressed, out_size);
}
