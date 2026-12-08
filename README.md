# Warehouse Robot Coordination and Parallel Image Processing Simulator

## 1. Overview
This project simulates an automated warehouse in which multiple mobile robots navigate an $N \times N$ grid, avoiding fixed obstacles and other robots to reach their targets. When a robot reaches its destination, it generates a PGM grayscale image and compresses it using Run-Length Encoding (RLE).

The system features:
- **Sequential implementation**: Baseline for correctness and performance.
- **OpenMP implementation**: Shared-memory parallel robot simulation, parallel block-based RLE compression, and irregular workload integration (static vs. dynamic scheduling).
- **MPI implementation**: Distributed-memory parallel RLE compression/decompression and robot coordination bonus.

---

## 2. Prerequisites
- GCC (GNU Compiler Collection) with OpenMP support (`-fopenmp`).
- OpenMPI (`mpicc`).
- GNU Make.
- Python 3 with `matplotlib` (for generating benchmark plots).

---

## 3. Compilation & Build Targets
Build all targets using `make`:
```bash
make          # Builds seq, openmp, mpi, and runs tests
make seq      # Builds sequential executable (main_seq)
make openmp   # Builds OpenMP executable (main_openmp)
make mpi      # Builds MPI executable (main_mpi)
make test     # Compiles and executes test suite
make bench    # Runs performance benchmark suite
make plots    # Generates performance graphs
make clean    # Cleans build artifacts and results
```

---

## 4. Execution Examples

### Sequential Execution
```bash
./main_seq data/config.txt
```

### OpenMP Execution
```bash
./main_openmp 4 data/config.txt
```
*(Runs OpenMP simulation and RLE with 4 threads)*

### MPI Execution
```bash
mpirun -np 4 ./main_mpi data/config.txt
```
*(Runs MPI distributed RLE and coordinator simulation with 4 processes)*

---

## 5. Configuration Parameters (`data/config.txt`)
- `N`: Grid dimension ($N \times N$).
- `NB_ROBOTS`: Total number of mobile robots.
- `NB_ITERATIONS`: Maximum simulation iterations.
- `NB_OBSTACLES`: Number of fixed obstacles.
- `SEUIL_BLOCAGE`: Immobility threshold for blocked state.
- `GRAINE`: Random seed for reproducibility.
- `AFFICHAGE`: Display flag (1: print ASCII grid, 0: quiet mode).
