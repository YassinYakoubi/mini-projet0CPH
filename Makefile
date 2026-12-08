CC = gcc
MPICC = mpicc
CFLAGS = -Wall -Wextra -O2 -Iinclude
LDFLAGS = -lm

all: seq openmp mpi test

seq: src/main_seq.c src/config.c src/grid.c src/robot.c src/simulation_seq.c src/rle_seq.c src/pgm.c src/image_generator.c src/utils.c
	$(CC) $(CFLAGS) $^ -o main_seq $(LDFLAGS)

openmp: src/main_openmp.c src/config.c src/grid.c src/robot.c src/simulation_seq.c src/simulation_openmp.c src/rle_seq.c src/rle_openmp.c src/pgm.c src/image_generator.c src/integration.c src/benchmark.c src/utils.c
	$(CC) $(CFLAGS) -fopenmp $^ -o main_openmp $(LDFLAGS)

mpi: src/main_mpi.c src/config.c src/grid.c src/robot.c src/simulation_seq.c src/simulation_mpi.c src/rle_seq.c src/rle_mpi.c src/pgm.c src/image_generator.c src/utils.c
	$(MPICC) $(CFLAGS) $^ -o main_mpi $(LDFLAGS)

test: tests/test_simulation.c tests/test_rle.c tests/test_pgm.c src/config.c src/grid.c src/robot.c src/simulation_seq.c src/rle_seq.c src/pgm.c src/image_generator.c src/utils.c
	$(CC) $(CFLAGS) tests/test_simulation.c src/config.c src/grid.c src/robot.c src/simulation_seq.c src/utils.c -o test_simulation $(LDFLAGS)
	$(CC) $(CFLAGS) tests/test_rle.c src/rle_seq.c src/utils.c -o test_rle $(LDFLAGS)
	$(CC) $(CFLAGS) tests/test_pgm.c src/pgm.c src/image_generator.c src/utils.c -o test_pgm $(LDFLAGS)
	./test_simulation
	./test_rle
	./test_pgm

bench: openmp
	./main_openmp 4 data/config.txt

plots:
	python3 -I scripts/plot_benchmarks.py

clean:
	rm -f main_seq main_openmp main_mpi test_simulation test_rle test_pgm
	rm -rf results/*.csv results/*.pgm results/*.png
