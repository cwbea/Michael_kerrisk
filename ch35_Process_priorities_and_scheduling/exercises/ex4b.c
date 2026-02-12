#define _GNU_SOURCE
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define SIZE 10000000

int main(int argc, char *argv[])
{
	int fd[2];
	cpu_set_t mask;
	pid_t pid;
	char *buffer;
	struct timespec start, end;
	double elapsed;

	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s same|different\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int mode_same = (strcmp(argv[1], "same") == 0);

	//create a pipe
	if (pipe(fd) == -1)
	{
		perror("pipe");
		exit(EXIT_FAILURE);
	}

	buffer = malloc(SIZE);
	if (!buffer)
	{
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	memset(buffer, 'A', SIZE);


	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		CPU_ZERO(&mask);
		if (mode_same)
			CPU_SET(0, &mask);
		else
			CPU_SET(1, &mask);

		if (sched_setaffinity(0, sizeof(mask), &mask) == -1)
		{
			perror("sched_setaffinity");
			exit(EXIT_FAILURE);
		}

	close(fd[1]);

	//Read loop
	ssize_t total = 0, n;
	while ((n = read(fd[0], buffer, SIZE)) > 0)
	{
		total += n;
	}

	printf("Child %d read %zd bytes\n", getpid(), total);

	close(fd[0]);
	free(buffer);
	}

	else
	{
		CPU_ZERO(&mask);
		CPU_SET(0, &mask); //parent always on CPU 0
		if (sched_setaffinity(0, sizeof(mask), &mask) == -1)
		{
			perror("sched_setaffinity (parent)");
			exit(EXIT_FAILURE);
		}

		close(fd[0]);

		//start timing
		clock_gettime(CLOCK_MONOTONIC, &start);

		//write loop
		ssize_t total = 0, n;
		while (total < SIZE)
		{
			n = write(fd[1], buffer + total, SIZE - total);
			if (n == -1)
			{
				perror("write");
				exit(EXIT_FAILURE);
			}
			total += n;
		}

		//stop timing
		clock_gettime(CLOCK_MONOTONIC, &end);

		elapsed = (end.tv_sec - start.tv_sec) + 
			(end.tv_nsec - start.tv_nsec) / 1e9;

		printf("Parent %d wrote %zd bytes in %.3f seconds\n", 
				getpid(), total, elapsed);

		close(fd[1]);
		free(buffer);
	}


	return 0;
}

	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	

	

