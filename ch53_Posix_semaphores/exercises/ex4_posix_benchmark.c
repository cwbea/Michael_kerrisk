#include "ex4_semaphore_benchmark.h"
#include <semaphore.h>

int main(int argc, char *argv[])
{
	sem_t semaphore;
	long num_iterations;
	struct timespec start, end;
	double elapsed_ms;

	if (argc != 2)
	{
		print_usage(argv[0]);
	}

	num_iterations = atol(argv[1]);
	if (num_iterations <= 0)
	{
		fprintf(stderr, "Error: num_iterations must be positive\n");
		exit(EXIT_FAILURE);
	}

	//initialize unnamed semaphore with initial value 1
	//0 means not shared btw processes
	if (sem_init(&semaphore, 0, 1) == -1)
	{
		perror("sem_init");
		exit(EXIT_FAILURE);
	}

	printf("POSIX semaphore benchmark\n");
	printf("Iterations: %ld\n", num_iterations);
	printf("Starting benchmark...\n");

	//record start time
	if (clock_gettime(CLOCK_MONOTONIC, &start) == -1)
	{
		perror("clock_gettime");
		exit(EXIT_FAILURE);
	}

	//perform increment/decrement operation
	for (long i = 0; i < num_iterations; i++)
	{
		if (sem_wait(&semaphore) == -1)
		{
			perror("sem_wait");
			exit(EXIT_FAILURE);
		}

		if (sem_post(&semaphore) == -1)
		{
			perror("sem_post");
			exit(EXIT_FAILURE);
		}
	}

	//record end time
	if (clock_gettime(CLOCK_MONOTONIC, &end) == -1)
	{
		perror("clock_gettime");
		exit(EXIT_FAILURE);
	}

	//calculate and display results
	elapsed_ms = get_time_diff_ms(&start, &end);

	printf("Benchmark completed!\n");
	printf("Total time: %.2f ms\n", elapsed_ms);
	printf("Operations performed: %ld\n", num_iterations * 2);
	printf("Time per operation: %.6f microseconds\n",
			            (elapsed_ms * 1000.0) / (num_iterations * 2));

	//cleanup
	if (sem_destroy(&semaphore) == -1)
	{
		perror("sem_destroy");
		exit(EXIT_FAILURE);
	}

	return 0;
}



