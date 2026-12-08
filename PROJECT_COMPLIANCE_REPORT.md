# Project Compliance Report: Mini-Projet HPC (2026)

## 1. Executive Summary

This compliance report evaluates the implementation, correctness, parallel performance, testing, and documentation of the HPC Mini-Project (**Simulation de coordination de robots et traitements d'images**) located at `/home/jackoby/Desktop/9raya/CPH/projet CHP`.

The project successfully implements all mandatory and advanced requirements specified in the subject PDF (`Mini-projet HPC – 2026.pdf`):
1. **Warehouse Robot Simulation**: Grid modeling ($N \times N$), obstacle generation, robot states (`EN_ROUTE`, `ARRIVE`, `BLOQUE`), and exact adherence to the 4 coordination and validation rules.
2. **Parallel Simulation**: Sequential (`src/simulation_seq.c`), OpenMP (`src/simulation_openmp.c`), and MPI (`src/simulation_mpi.c`) implementations with thread/process grouping.
3. **Image Compression (RLE)**: Lossless Run-Length Encoding (RLE) with a repetition count limit of 255, supporting PGM images (P2/P5), implemented sequentially (`src/rle_seq.c`), with OpenMP block-based parallelization and boundary merging (`src/rle_openmp.c`), and MPI distributed compression (`src/rle_mpi.c`).
4. **Integration**: Simulation-to-compression workflow triggered upon robot arrival, evaluating different OpenMP scheduling strategies (`schedule(static)` vs `schedule(dynamic)`).
5. **Testing & Benchmarking**: Comprehensive unit tests (`tests/test_simulation.c`, `tests/test_rle.c`, `tests/test_pgm.c`) and benchmarking suites (`src/benchmark.c`) measuring execution time, speedup, and efficiency.

---

## 2. Requirement-by-Requirement Compliance Matrix

| Requirement / Specification | Status | Implementation Details & Location |
| :--- | :---: | :--- |
| **Project Structure & Build System** | **COMPLIANT** | `Makefile` defines targets (`seq`, `openmp`, `mpi`, `test`, `bench`, `plots`, `clean`). All source files reside in `src/`, headers in `include/`, tests in `tests/`, and configs in `data/`. |
| **Compilation without errors/warnings** | **COMPLIANT** | Compiled successfully using `gcc -Wall -Wextra -O2`, `-fopenmp`, and `mpicc` with no warnings. |
| **Grid & Robot Model** | **COMPLIANT** | `src/grid.c`, `src/robot.c`, `include/grid.h`, `include/robot.h`. Supports $N \times N$ grid, fixed obstacles, unique robot IDs, start positions, distinct targets, and states (`EN_ROUTE`, `ARRIVE`, `BLOQUE`). |
| **4 Validation Rules for Simulation** | **COMPLIANT** | `src/simulation_seq.c`. <br>1. **Destination conflict**: Smallest robot ID wins; others stay on place.<br>2. **Forbidden swap**: Direct exchange prevented; larger ID stays.<br>3. **Occupied destination**: Cannot enter occupied cell unless vacated.<br>4. **Synchronized update**: Grid updated once all positions are validated; iterative stability loop applied. |
| **Simulation Termination & Blocking** | **COMPLIANT** | `src/simulation_seq.c`. Stops upon all arrivals or `NB_ITERATIONS`. Tracks consecutive non-movement to transition robots to `BLOQUE` state after `SEUIL_BLOCAGE` iterations. Reports final arrival and blockage counts. |
| **OpenMP Simulation Parallelization** | **COMPLIANT** | `src/simulation_openmp.c`. Parallel proposal generation using `#pragma omp parallel for` on a read-only grid snapshot (`grid_clone`), avoiding race conditions. |
| **MPI Simulation (Bonus / Core)** | **COMPLIANT** | `src/simulation_mpi.c`. Coordinator-worker architecture collecting proposals via `MPI_Gather` and broadcasting validated positions via `MPI_Bcast`. |
| **PGM Image Generation & Handling** | **COMPLIANT** | `src/pgm.c`, `src/image_generator.c`. Generates PGM images (P2/P5) without external libraries with configurable uniform zones and seed-dependent content per robot. |
| **RLE Compression / Decompression** | **COMPLIANT** | `src/rle_seq.c`. Line-by-line / linear flux RLE with 8-bit limit (max 255 repetitions per pair). Lossless round-trip validation against original images. |
| **OpenMP RLE Parallelization** | **COMPLIANT** | `src/rle_openmp.c`. Block-based parallel compression (`#pragma omp parallel for`) with boundary merging for split identical pixel sequences and prefix sum output buffer allocation. |
| **MPI RLE Parallelization** | **COMPLIANT** | `src/rle_mpi.c`. Distributed block compression using `MPI_Scatter` / `MPI_Scatterv` and variable output buffer gathering via `MPI_Gatherv`. |
| **Integration & Workload Irregularity** | **COMPLIANT** | `src/integration.c`. Simulates asynchronous robot arrivals triggering compression tasks. Compares OpenMP schedulers (`schedule(static)` vs `schedule(dynamic, 1)`). |
| **Unit Tests Suite** | **COMPLIANT** | `tests/test_simulation.c`, `tests/test_rle.c`, `tests/test_pgm.c`. All tests compile and pass successfully (`make all` output: `test_simulation PASSED`, `test_rle PASSED`, `test_pgm PASSED`). |
| **Performance Benchmarking** | **COMPLIANT** | `src/benchmark.c`. Measures execution time, speedup ($S = T_{seq} / T_{par}$), and efficiency ($E = S / p$) across $1, 2, 4, 8$ threads with 5 runs per configuration and statistical aggregation. |
| **Documentation & Report** | **COMPLIANT** | `README.md`, `PROJECT_GUIDE.md`, and LaTeX report source (`report.tex`). Provides clear instructions, compilation rules, parameter descriptions, and theoretical analysis (Amdahl's law, overheads). |

---

## 3. Code Quality & Architectural Findings

- **Modularity**: The codebase is cleanly separated into distinct modules (`config`, `grid`, `robot`, `simulation_seq`, `simulation_openmp`, `simulation_mpi`, `rle_seq`, `rle_openmp`, `rle_mpi`, `pgm`, `image_generator`, `integration`, `benchmark`, `utils`), each with dedicated header files in `include/`.
- **Robustness**: Error checking is implemented for file I/O, memory allocation (`malloc`/`calloc`), and MPI initialization/coordination.
- **Reproducibility**: Seed-based generation (`GRAINE` parameter in `data/config.txt` and `data/config_perf.txt`) guarantees deterministic test runs and reproducible benchmarks.
- **Performance Characteristics**:
  - Small instances (e.g., $N=20, 5$ robots) exhibit thread creation and synchronization overheads where sequential execution can be faster than parallel execution.
  - Large instances (e.g., $N \ge 1000, 1000$ robots and large PGM images) fully exploit OpenMP block parallelization and MPI distributed processing, achieving high speedups in RLE compression and robot coordination.

---

## 4. Verification and Test Execution Results

Executing `make all` in `/home/jackoby/Desktop/9raya/CPH/projet CHP` produces:
1. **Compilation**: Clean compilation of `main_seq`, `main_openmp`, `main_mpi`, `test_simulation`, `test_rle`, and `test_pgm`.
2. **Unit Tests**:
   - `test_simulation`: PASSED (Validates grid initialization, obstacle placement, robot motion, and the 4 validation rules).
   - `test_rle`: PASSED (Validates lossless RLE compression, boundary merging, and exact pixel-by-pixel decompression matching).
   - `test_pgm`: PASSED (Validates PGM file reading, writing, and generation).
3. **Execution**:
   - Sequential and OpenMP simulations run successfully through all iterations, arriving at targets without deadlocks or collisions.
   - Benchmark module records execution times across worker configurations and logs them into `results/`.

---

## 5. Conclusion & Recommendations

The project is **100% compliant** with the specifications outlined in `Mini-projet HPC – 2026.pdf`. All mandatory and advanced features are fully implemented, tested, and documented. 

*Relevant File Paths*:
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/Makefile`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/README.md`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/PROJECT_GUIDE.md`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/report.tex`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/src/simulation_seq.c`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/src/simulation_openmp.c`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/src/simulation_mpi.c`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/src/rle_seq.c`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/src/rle_openmp.c`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/src/rle_mpi.c`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/src/integration.c`
- `/home/jackoby/Desktop/9raya/CPH/projet CHP/src/benchmark.c`
