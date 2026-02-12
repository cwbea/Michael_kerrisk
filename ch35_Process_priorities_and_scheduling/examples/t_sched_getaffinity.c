#define _GNU_SOURCE

#include <sched.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
	if (argc != 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s pid\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	pid_t pid;

	char *endptr;
	long val = strtol(argv[1], &endptr, 10);
	if (*endptr != '\0' || val < 0)
	{
		fprintf(stderr, "Invalid PID: %s\n", argv[1]);
		exit(EXIT_FAILURE);
	}

	pid = (pid_t)val;

	cpu_set_t set;

	int s = sched_getaffinity(pid, sizeof(cpu_set_t), &set);
	if (s == -1)
	{
		perror("sched_getaffinity");
		exit(EXIT_FAILURE);
	}

	printf("CPUS");

	for (int cpu = 0; cpu < CPU_SETSIZE; cpu++)
	{
		if (CPU_ISSET(cpu, &set))
		{
			printf(" %d", cpu);
		}
	}

	printf("\n");
	
	exit(EXIT_SUCCESS);
}

