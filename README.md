# Monte Carlo Simulation for Pi Using Parallel Programming

This project implements a Monte Carlo simulation to estimate the value of π (pi) using parallel programming techniques. The implementation compares serial and parallel execution times to demonstrate the performance benefits of parallelization.

## Overview

The Monte Carlo method for estimating π works by:
1. Randomly generating points within a unit square (0 ≤ x ≤ 1, 0 ≤ y ≤ 1)
2. Counting how many points fall inside a unit circle inscribed in the square
3. Using the ratio of points inside the circle to total points to estimate π

The formula used is: **π ≈ 4 × (points inside circle / total points)**

## Project Structure

- `pi_openmp.c` - OpenMP implementation (shared-memory parallelization)
- `pi_openmpi.c` - OpenMPI implementation (distributed-memory parallelization)
- `HPC PI Calculation Project Report.pdf` - Detailed project report

## Requirements

### For OpenMP (`pi_openmp.c`):
- C compiler with OpenMP support (GCC, Clang, or MSVC)
- OpenMP library

### For OpenMPI (`pi_openmpi.c`):
- C compiler (GCC, Clang, or MSVC)
- OpenMPI library

## Compilation

### Compile OpenMP version:
```bash
gcc -fopenmp -o pi_openmp pi_openmp.c -lm
```

### Compile OpenMPI version:
```bash
mpicc -o pi_openmpi pi_openmpi.c -lm
```

**Note:** On some systems, you may need to use `mpicc` with OpenMP flags if you want OpenMP support as well:
```bash
mpicc -fopenmp -o pi_openmpi pi_openmpi.c -lm
```

## Usage

### Running OpenMP version:
```bash
./pi_openmp
```

To set the number of threads explicitly, use the `OMP_NUM_THREADS` environment variable:
```bash
export OMP_NUM_THREADS=4
./pi_openmp
```

### Running OpenMPI version:
```bash
mpirun -np 4 ./pi_openmpi
```

Where `-np 4` specifies the number of processes to use. You can change this value to run with different numbers of processes.

## Configuration

Both programs use **1,000,000 points** by default. To change this, modify the `npoints` variable in the source code:

```c
int npoints = 1000000;  // Change this value
```

## Output

Both programs display results in a formatted table showing:
- **PI Estimate**: The calculated value of π
- **Execution Time**: Time taken for parallel execution (in seconds)
- **Speedup**: Ratio of serial time to parallel time
- **Efficiency**: Speedup divided by number of threads/processes

Example output format:
```
|-----------------------------------------------------------------------|
| Executed By : Hazami (215664) & Aliss (214007)                        |
|-----------------------------------------------------------------------|
| Sequential time : 0.123456                                            |
|-----------------------------------------------------------------------|
| Number of Threads : 4                                                 |
|-----------------------------------------------------------------------|
|                              with OpenMP                              |
|-----------------------------------------------------------------------|
| PI Estimate      | Execution Time  | Speedup         | Efficiency     |
|-----------------------------------------------------------------------|
| 3.141593         | 0.034567        | 3.571429        | 0.892857       |
|-----------------------------------------------------------------------|
```

## Performance Metrics

- **Speedup**: Measures how much faster the parallel version is compared to serial execution
  - Speedup = Serial Time / Parallel Time
  - Ideal speedup equals the number of threads/processes

- **Efficiency**: Measures how effectively parallel resources are utilized
  - Efficiency = Speedup / Number of Threads (or Processes)
  - Ranges from 0 to 1, where 1 indicates perfect efficiency

## Authors

- Hazami (215664)
- Aliss (214007)

## Notes

- The random number generator uses thread/process-specific seeds to ensure independence
- The OpenMP version uses reduction operations to safely combine results from multiple threads
- The OpenMPI version uses `MPI_Reduce` to combine results from all processes
- Both implementations ensure thread/process-safe random number generation

## License

This project is part of an HPC (High Performance Computing) course assignment.

