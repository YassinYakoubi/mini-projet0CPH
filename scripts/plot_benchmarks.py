#!/usr/bin/env python3
import os
import matplotlib.pyplot as plt

def plot_data():
    os.makedirs('results', exist_ok=True)

    # Check if simulation benchmark CSV exists
    sim_csv = 'results/benchmark_simulation.csv'
    if os.path.exists(sim_csv):
        workers = []
        times = []
        speedups = []

        with open(sim_csv, 'r') as f:
            lines = f.readlines()[1:] # Skip header
            for line in lines:
                parts = line.strip().split(',')
                if len(parts) >= 5 and parts[0] == 'OpenMP':
                    workers.append(int(parts[1]))
                    times.append(float(parts[2]))
                    speedups.append(float(parts[3]))

        if workers:
            plt.figure(figsize=(10, 5))

            plt.subplot(1, 2, 1)
            plt.plot(workers, times, marker='o', color='#2563eb', linewidth=2)
            plt.title('OpenMP Simulation Runtime')
            plt.xlabel('Threads')
            plt.ylabel('Time (s)')
            plt.grid(True, linestyle='--', alpha=0.7)

            plt.subplot(1, 2, 2)
            plt.plot(workers, speedups, marker='s', color='#16a34a', linewidth=2)
            plt.plot(workers, workers, linestyle='--', color='#9ca3af', label='Ideal Speedup')
            plt.title('OpenMP Simulation Speedup')
            plt.xlabel('Threads')
            plt.ylabel('Speedup (S)')
            plt.legend()
            plt.grid(True, linestyle='--', alpha=0.7)

            plt.tight_layout()
            plt.savefig('results/simulation_benchmark.png', dpi=300)
            plt.close()
            print("Saved results/simulation_benchmark.png")

    # Check if RLE benchmark CSV exists
    rle_csv = 'results/benchmark_rle.csv'
    if os.path.exists(rle_csv):
        workers = []
        times = []
        speedups = []

        with open(rle_csv, 'r') as f:
            lines = f.readlines()[1:]
            for line in lines:
                parts = line.strip().split(',')
                if len(parts) >= 5 and parts[0] == 'OpenMP':
                    workers.append(int(parts[1]))
                    times.append(float(parts[2]))
                    speedups.append(float(parts[3]))

        if workers:
            plt.figure(figsize=(10, 5))

            plt.subplot(1, 2, 1)
            plt.plot(workers, times, marker='o', color='#ea580c', linewidth=2)
            plt.title('OpenMP RLE Compression Runtime')
            plt.xlabel('Threads')
            plt.ylabel('Time (s)')
            plt.grid(True, linestyle='--', alpha=0.7)

            plt.subplot(1, 2, 2)
            plt.plot(workers, speedups, marker='s', color='#9333ea', linewidth=2)
            plt.plot(workers, workers, linestyle='--', color='#9ca3af', label='Ideal Speedup')
            plt.title('OpenMP RLE Speedup')
            plt.xlabel('Threads')
            plt.ylabel('Speedup (S)')
            plt.legend()
            plt.grid(True, linestyle='--', alpha=0.7)

            plt.tight_layout()
            plt.savefig('results/rle_benchmark.png', dpi=300)
            plt.close()
            print("Saved results/rle_benchmark.png")

if __name__ == '__main__':
    plot_data()
