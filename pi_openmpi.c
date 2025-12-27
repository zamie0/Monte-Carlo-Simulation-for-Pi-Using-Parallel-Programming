#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

int main(int argc, char* argv[]) {
    int npoints = 1000000;  // Total number of points
    int circle_count_local = 0; // Points inside the circle (local to process)
    int circle_count_global = 0; // Points inside the circle (global)
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int num = npoints / size;  // Points per process

    // Start timer for parallel computation
    double start_time_parallel = MPI_Wtime();

    // Monte Carlo simulation for each process
    unsigned int seed = rank;  // Seed for random number generator
    for (int j = 0; j < num; j++) {
        double xcoordinate = (double)rand_r(&seed) / RAND_MAX;  // Random number between 0 and 1
        double ycoordinate = (double)rand_r(&seed) / RAND_MAX;  // Random number between 0 and 1

        // Check if the point is inside the unit circle
        if (xcoordinate * xcoordinate + ycoordinate * ycoordinate <= 1.0) {
            circle_count_local++;
        }
    }

    // Reduce results to compute the global circle count
    MPI_Reduce(&circle_count_local, &circle_count_global, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    // End timer for parallel computation
    double end_time_parallel = MPI_Wtime();
    double execution_time_parallel = end_time_parallel - start_time_parallel;

    if (rank == 0) {
        // Estimate Pi
        double pi_parallel = 4.0 * circle_count_global / npoints;

        // Serial computation
        int circle_count_serial = 0;
        double start_time_serial = MPI_Wtime();
	unsigned int seed = rank;  // Seed for random number generator
        for (int i = 0; i < npoints; i++) {
            double xcoordinate = (double)rand_r(&seed) / RAND_MAX;  // Random number between 0 and 1
            double ycoordinate = (double)rand_r(&seed) / RAND_MAX;  // Random number between 0 and 1

            // Check if the point is inside the unit circle
            if (xcoordinate * xcoordinate + ycoordinate * ycoordinate <= 1.0) {
                circle_count_serial++;
            }
        }
        double end_time_serial = MPI_Wtime();
        double pi_serial = 4.0 * circle_count_serial / npoints;
        double execution_time_serial = end_time_serial - start_time_serial;

        // Calculate speedup and efficiency
        double speedup = execution_time_serial / execution_time_parallel;
        double efficiency = speedup / size;

        // Print the results
        printf("|-----------------------------------------------------------------------|\n");
    	printf("| Executed By : Hazami (215664) & Aliss (214007)                        |\n");
    	printf("|-----------------------------------------------------------------------|\n");
    	printf("| Sequential time : %-f                                            |\n" ,  execution_time_serial);
    	printf("|-----------------------------------------------------------------------|\n");
    	printf("| Number of Processors : %-d                                              |\n" , size);
    	printf("|-----------------------------------------------------------------------|\n");
    	printf("|                             with OpenMPI                              |\n");
    	printf("|-----------------------------------------------------------------------|\n");
    	printf("| %-15s | %-15s | %-15s | %-15s |\n", "PI Estimate","Execution Time","Speedup","Efficiency");
    	printf("|-----------------------------------------------------------------------|\n");
    	printf("| %-15f | %-15f | %-15f | %-15f |\n", pi_parallel, execution_time_parallel, speedup, efficiency);
    	printf("|-----------------------------------------------------------------------|\n");

    }

    MPI_Finalize();
    return 0;
}
