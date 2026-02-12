#include <sys/resource.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "print_rlimit.h"

int main(int argc, char *argv[])
{
	struct rlimit rl;
	int j;
	pid_t childPid;

	if (argc < 2 || argc > 3 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s soft-limit [hard-limit]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	printRlimit("initial maximum process limits: ", RLIMIT_NPROC);

	//set new process limits (hard == soft if not specified)
	rl.rlim_cur = (argv[1][0] == 'i') ? RLIM_INFINITY :
		strtoll(argv[1], NULL, 10);

	rl.rlim_max = (argc == 2) ? rl.rlim_cur :
		(argv[2][0] == 'i') ? RLIM_INFINITY:
		strtoll(argv[2], NULL, 10);

	//Apply the new limit
	if (setrlimit(RLIMIT_NPROC, &rl) == -1)
	{
		perror("setrlimit");
		exit(EXIT_FAILURE);
	}

	printRlimit("New maximum process limits: ", RLIMIT_NPROC);

	//create as many children as possible
	for (j = 1; ;j++)
	{
		switch (childPid = fork())
		{
			case -1:
				perror("fork");
				exit(EXIT_FAILURE);

			case 0:
				_exit(EXIT_SUCCESS);

			default:
				printf("Child %d (PID=%ld) started\n", j,
						(long) childPid);
				break;
		}
	}

	return 0;
}
