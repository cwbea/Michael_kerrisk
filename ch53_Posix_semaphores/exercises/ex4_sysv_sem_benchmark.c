#include "ex4_semaphore_benchmark.h"
#include <sys/sem.h>
#include <sys/ipc.h>

union semun
{
	int val;		//value for SETVAL
	struct semid_ds *buf;	//buffer for IPC_STAT, IPC_SET
	unsigned short *array;  //Array for GETALL, SETALL
};


int main(int argc, char *argv[])
{
	int sem_id;
	long num_iterations;
	struct timespec start, end;
	double elapsed_ms;
	union semun arg;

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

	//create sys v semaphore set with 1 semaphore
	sem_id = semget(IPC_PRIVATE, 1, 0600);	
	if (sem_id == -1)
	{
		perror("sem_get");
		exit(EXIT_FAILURE);
	}

	//initialize semaphore to value 1
	arg.val = 1;
	if (semctl(sem_id, 0, SETVAL, arg) == -1)
	{
		perror("semctl SETVAL");
		exit(EXIT_FAILURE);
	}

	printf("System V semaphore benchmark\n");
	printf("Iterations: %ld\n", num_iterations);
	printf("Starting benchmark...\n");
	
	struct sembuf sop;	//structure for semaphore operations
	sop.sem_num = 0;	//operate on semaphore 0 in set
	sop.sem_flg = 0;	//no special flags (blocking operation)

	//record start time
	if (clock_gettime(CLOCK_MONOTONIC, &start) == -1)
	{
		perror("clock_gettime");
		exit(EXIT_FAILURE);
	}

	//perform increment/decrement operations
	for (long i = 0; i < num_iterations; i++)
	{
		sop.sem_op = -1;
		if (semop(sem_id, &sop, 1) == -1)
		{
			perror("semop wait");
			exit(EXIT_FAILURE);
		}

		sop.sem_op = 1;
		if (semop(sem_id, &sop, 1) == -1)
		{
			perror("semop post");
			exit(EXIT_FAILURE);
		}
	}

	//record end time
	if (clock_gettime(CLOCK_MONOTONIC, &end) == -1)
	{
		perror("clock_gettime");
		exit(EXIT_FAILURE);
	}

	elapsed_ms = get_time_diff_ms(&start, &end);

	printf("Benchmark completed!\n");
	printf("Total time: %.2f ms\n", elapsed_ms);
	printf("Operations performed: %ld\n", num_iterations * 2);
	printf("Time per operation: %.6f microseconds\n",
			            (elapsed_ms * 10000.0) / (num_iterations * 2));

	//cleanup
	if (semctl(sem_id, 0, IPC_RMID) == -1)
	{
		perror("semctl IPC_RMID");
		exit(EXIT_FAILURE);
	}

	return 0;
}
	



