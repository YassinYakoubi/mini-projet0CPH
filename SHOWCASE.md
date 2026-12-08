# Warehouse Robot Coordination and Parallel Image Processing Simulator

Welcome to the **Warehouse Robot Coordination and Parallel Image Processing Simulator** HPC project! This project models an automated warehouse simulation combined with parallel image compression (Run-Length Encoding) using Sequential, OpenMP, and MPI paradigms in C.

## 🚀 Quick Execution Guide

To run the project with clear, colorized, and well-structured terminal output, use the provided execution targets via `make`:

```bash
# 1. Build everything (Seq, OpenMP, MPI binaries + unit tests)
make

# 2. Run sequential simulation and RLE compression
./main_seq data/config.txt

# 3. Run OpenMP parallel simulation and integration benchmark (e.g., 4 threads)
./main_openmp 4 data/config.txt

# 4. Run MPI distributed simulation and RLE compression (e.g., 4 processes)
mpirun -np 4 ./main_mpi data/config.txt

# 5. Run unit tests
make test

# 6. Run performance benchmarks and generate charts
make bench
make plots
```

---

## 📊 Summary of Implemented Features

1. **Warehouse Robot Simulation**:
   - $N \times N$ grid with deterministic obstacles.
   - 4 Collision & Coordination Rules: Destination conflict (lowest ID wins), forbidden swap, occupied destination, and repeated synchronization until stability.
   - State tracking (`EN_ROUTE`, `ARRIVE`, `BLOQUE`) with immobility threshold (`SEUIL_BLOCAGE`).

2. **Parallel Processing**:
   - **OpenMP**: Shared-memory parallel robot proposals (`#pragma omp parallel for schedule(static)`), block-based RLE compression with boundary merging, and irregular workload integration comparisons (`schedule(static)` vs `schedule(dynamic)`).
   - **MPI**: Distributed RLE compression/decompression using `MPI_Scatter` and `MPI_Gatherv`, plus coordinator-worker robot simulation.

3. **Image Processing & RLE**:
   - Lossless PGM image generation (P2 ASCII and P5 Binary) without external libraries.
   - Run-Length Encoding with an 8-bit repetition count limit (max 255) and rigorous lossless round-trip verification.

4. **Testing & Benchmarking**:
   - Dedicated unit tests for simulation, RLE, and PGM handling.
   - Comprehensive benchmarking measuring execution times, speedups ($S = T_{seq}/T_{par}$), and efficiencies ($E = S/p$).
