#define _GNU_SOURCE

#include <sched.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <ctype.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 3 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s pid mask\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	pid_t pid;
	char *endptr;

	long val_pid = strtol(argv[1], &endptr, 10);
	if (*endptr == -1 || val_pid < 0)
	{
		fprintf(stderr, "Invalid PID: %s\n", argv[1]);
		exit(EXIT_FAILURE);
	}

	pid = (pid_t) val_pid;

	//mask parsing
	unsigned long mask;
	long val_mask = strtol(argv[2], &endptr, 0);
	if (*endptr != '\0' || val_mask < 0)
	{
		fprintf(stderr, "Invalid mask: %s\n", argv[2]);
		exit(EXIT_FAILURE);
	}

	mask = (unsigned long) val_mask;

	cpu_set_t set;

	CPU_ZERO(&set);

	//fill CPU set according to bits in the mask, 
	//shifting mask to the right each time
	for (int cpu = 0; mask > 0; cpu++, mask >>= 1)
	{
		if (mask & 1)
		{
			CPU_SET(cpu, &set);
		}
	}

	if (sched_setaffinity(pid, sizeof(set), &set) == -1)
	{
		perror("sched_setaffinity");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}
	

