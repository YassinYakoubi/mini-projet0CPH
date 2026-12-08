# Project Technical and Educational Guide (`PROJECT_GUIDE.md`)

## 1. General Explanation
This project models an automated warehouse simulation combined with parallel image compression (Run-Length Encoding). It demonstrates high-performance computing principles using both shared-memory (`OpenMP`) and distributed-memory (`MPI`) paradigms in C.

### Key Components:
1. **Warehouse Grid & Robot Coordination**: Robots move across an $N \times N$ grid towards distinct targets. Collision rules (destination conflict, forbidden swap, occupied destination, and repeated validation) ensure deterministic and safe navigation.
2. **PGM Image Processing & RLE**: Images in P2 (ASCII) and P5 (Binary) formats are compressed using RLE with a strict 255 repetition count limit per pair. Block-based parallel compression handles block boundaries and variable output sizes.
3. **Integration**: Robot arrivals trigger image generation and compression, forming an irregular workload compared across OpenMP static and dynamic scheduling.
4. **Performance Benchmarking**: Evaluates speedup $S = T_{seq} / T_{par}$ and efficiency $E = S / p$ across worker counts.

---

## 2. File-by-File Technical Documentation

### Header Files (`include/`)
- **`common.h`**: Defines core enums (`CellType`, `RobotState`, `Direction`) and `Position` structure.
- **`config.h`**: Configuration structure and `config_load` declaration.
- **`grid.h`**: Grid representation, allocation, cloning, bounds checking, and ASCII display.
- **`robot.h`**: Robot data model (`id`, `pos`, `target`, `state`, `immobility_count`).
- **`simulation.h`**: Declares sequential, OpenMP, and MPI simulation entry points.
- **`rle.h`**: RLE pair (`RLEPair`) and buffer (`RLEBuffer`) structures, sequential, OpenMP, and MPI compression/decompression declarations.
- **`pgm.h`**: PGM image structure (`width`, `height`, `max_val`, `format`, `data`), reading, writing, and generation.
- **`utils.h`**: Safe memory allocation (`xmalloc`, `xcalloc`, `xrealloc`), high-res timing (`get_time`), and error handling (`error_exit`).
- **`benchmark.h`**: Benchmarking statistics and CSV export.
- **`integration.h`**: Robot arrival workflow and scheduling comparison.

### Source Files (`src/`)
- **`utils.c`**: Implements robust wrappers for memory allocation and wall-clock timer (`gettimeofday`).
- **`config.c`**: Parses key-value configuration files with robust fallback defaults.
- **`grid.c`**: Manages $N \times N$ grid allocation, obstacle placement via deterministic random seed, cloning for read-only snapshots, and formatted ASCII display.
- **`robot.c`**: Initializes robots with unique non-overlapping start and target coordinates avoiding obstacles.
- **`simulation_seq.c`**: Implements Phase 1 (proposal generation toward targets with deterministic alternative ordering) and Phase 2 (collision validation rules: destination conflict, forbidden swap, occupied destination, repeated validation until stability, and synchronized grid update).
- **`simulation_openmp.c`**: Parallelizes proposal generation using `#pragma omp parallel for schedule(static)` over a read-only grid snapshot.
- **`simulation_mpi.c`**: Implements optional bonus MPI robot simulation using coordinator-worker pattern.
- **`pgm.c`**: Parses PGM P2 (ASCII) and P5 (Binary) headers, comments, whitespace, and pixel buffers without external libraries.
- **`image_generator.c`**: Generates deterministic synthetic images with uniform regions and variable run lengths.
- **`rle_seq.c`**: Implements sequential RLE compression and decompression with 255 repetition count limit per pair.
- **`rle_openmp.c`**: Implements block-based parallel RLE compression with OpenMP, merging boundary runs safely.
- **`rle_mpi.c`**: Implements distributed MPI RLE compression using `MPI_Scatter` and `MPI_Gatherv`.
- **`integration.c`**: Connects robot arrivals to synthetic image generation and compression, comparing OpenMP `schedule(static)` and `schedule(dynamic)`.
- **`benchmark.c`**: Executes measurement repetitions across worker counts (1, 2, 4, 8) and logs metrics to CSV.
- **`main_seq.c`, `main_openmp.c`, `main_mpi.c`**: Executable entry points for sequential, OpenMP, and MPI modes.

---

## 3. Sophisticated Concepts & Educational Explanations

- **OpenMP (`#pragma omp parallel for`)**: Shared-memory parallel loop construct that distributes iterations across threads. Used here for robot proposals and independent RLE blocks.
- **Read-Only Snapshot**: During proposal generation, threads read from a cloned grid snapshot (`grid_clone`) to prevent data races, ensuring deterministic behavior.
- **Repeated Validation**: Collision resolution is repeated until stability because canceling a movement can cascade and invalidate other proposals.
- **MPI Collective Communications**: `MPI_Scatter` distributes data chunks among distributed processes, while `MPI_Gatherv` gathers variable-sized compressed RLE buffers from each process.
- **Amdahl's Law**: Explains theoretical speedup limits due to sequential fractions in parallel applications.
