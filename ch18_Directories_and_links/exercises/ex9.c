/*fchdir() is faster, because it just switches the process’s current working
 *  directory using a file descriptor that already points to the directory, 
 *  without parsing pathnames.

chdir() is slower, because the kernel has to re-parse the path,
walk the directory tree, and do permission checks each time. */

#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#define ITERATIONS 100000

double time_diff(struct timespec start, struct timespec end)
{
	return (end.tv_sec - start.tv_sec) +
		(end.tv_nsec - start.tv_nsec) / 1e9;
}

int main(void)
{
	struct timespec start, end;
	char cwd[4096];

	if (getcwd(cwd, sizeof(cwd)) ==  NULL)
	{
		perror("getcwd");
		exit(EXIT_FAILURE);
	}

	int fd = open(".", O_RDONLY);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	if (clock_gettime(CLOCK_MONOTONIC, &start) == -1)
	{
		perror("clock_gettime");
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < ITERATIONS; i++)
	{
		if (chdir("/tmp") == -1)
		{
			if (chdir("/") == -1)
			{
				perror("chdir /tmp");
				exit(EXIT_FAILURE);
			}
		}

		if (chdir(cwd) == -1)
		{
			perror("chdir back");
			exit(EXIT_FAILURE);
		}
	}

	if (clock_gettime(CLOCK_MONOTONIC, &end) == -1)
	{
		perror("clock_gettime");
		exit(EXIT_FAILURE);
	}

	double chdir_time = time_diff(start, end);

	
	if (clock_gettime(CLOCK_MONOTONIC, &start) == -1)
	{
		perror("clock_gettime");
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < ITERATIONS; i++)
	{
		if (chdir("/tmp") == -1)
		{
			if (chdir("/") == -1)
			{
				perror("chdir /tmp");
				exit(EXIT_FAILURE);
			}
		}

		if (fchdir(fd) == -1)
		{
			perror("fchdir");
			exit(EXIT_FAILURE);
		}
	}

	if (clock_gettime(CLOCK_MONOTONIC, &end) == -1)
	{
		perror("clock_gettime");
		exit(EXIT_FAILURE);
	}

	double fchdir_time = time_diff(start, end);

	printf("Results after %d iterations:\n", ITERATIONS);
	printf("Using chdir(path): %.6f seconds\n", chdir_time);
	printf("Using fchdir(fd): %.6f seconds\n", fchdir_time);

	close(fd);

	return 0;
}

	
	


