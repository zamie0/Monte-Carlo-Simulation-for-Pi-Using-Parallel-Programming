#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

int main() {
    int npoints = 1000000;  // Total number of points
    int circle_count_serial = 0; // Points inside the circle (serial)
    int circle_count_parallel = 0; // Points inside the circle (parallel)
    unsigned int seed = omp_get_thread_num();  // Seed for random number generator
    // Serial computation
    double start_time_serial = omp_get_wtime();
    for (int i = 0; i < npoints; i++) {
        double xcoordinate = (double)rand_r(&seed) / RAND_MAX;  // Random number between 0 and 1
        double ycoordinate = (double)rand_r(&seed) / RAND_MAX;  // Random number between 0 and 1

        // Check if the point is inside the unit circle
        if (xcoordinate * xcoordinate + ycoordinate * ycoordinate <= 1.0) {
            circle_count_serial++;
        }
    }
    double end_time_serial = omp_get_wtime();
    double pi_serial = 4.0 * (circle_count_serial / npoints);
    double execution_time_serial = end_time_serial - start_time_serial;

    // Parallel computation
    int num_threads = omp_get_max_threads();  // Number of tasks (threads)
    int num = npoints / num_threads;  // Points per task

    double start_time_parallel = omp_get_wtime();
    #pragma omp parallel default(shared) reduction(+:circle_count_parallel)
    {
	unsigned int seed = omp_get_thread_num();  // Seed for random number generator
        for (int j = 0; j < num; j++) {
            double xcoordinate = (double)rand_r(&seed) / RAND_MAX;  // Random number between 0 and 1
            double ycoordinate = (double)rand_r(&seed) / RAND_MAX;  // Random number between 0 and 1

            // Check if the point is inside the unit circle
            if (xcoordinate * xcoordinate + ycoordinate * ycoordinate <= 1.0) {
                circle_count_parallel++;
            }
        }
    }
    double end_time_parallel = omp_get_wtime();
    double pi_parallel = 4.0 * circle_count_parallel / npoints;
    double execution_time_parallel = end_time_parallel - start_time_parallel;

    // Calculate speedup and efficiency
    double speedup = execution_time_serial / execution_time_parallel;
    double efficiency = speedup / num_threads;

    // Print the results
    printf("|-----------------------------------------------------------------------|\n");
    printf("| Executed By : Hazami (215664) & Aliss (214007)                        |\n");
    printf("|-----------------------------------------------------------------------|\n");
    printf("| Sequential time : %-f                                            |\n" ,  execution_time_serial);
    printf("|-----------------------------------------------------------------------|\n");
    printf("| Number of Threads : %-d                                                 |\n" , num_threads);
    printf("|-----------------------------------------------------------------------|\n");
    printf("|                              with OpenMP                              |\n");
    printf("|-----------------------------------------------------------------------|\n");
    printf("| %-15s | %-15s | %-15s | %-15s |\n", "PI Estimate","Execution Time","Speedup","Efficiency");
    printf("|-----------------------------------------------------------------------|\n");
    printf("| %-15f | %-15f | %-15f | %-15f |\n", pi_parallel, execution_time_parallel, speedup, efficiency);
    printf("|-----------------------------------------------------------------------|\n");
    return 0;
}
