#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
	int num_iterations = 100000;
	int i;
	pid_t pid;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s [fork|vfork] [num_iterations]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	if (argc > 2)
	{
		num_iterations = atoi(argv[2]);
		if (num_iterations <= 0)
		{
			fprintf(stderr, "Invalid iteration count.\n");
			exit(EXIT_FAILURE);
		}
	}

	int use_vfork = (argv[1][0] == 'v');

	for (i = 0; i < num_iterations; i++)
	{
		if (use_vfork)
		{
			pid = vfork();
		}
		else
		{
			pid = fork();
		}

		if (pid < 0)
		{
			perror("fork/vfork");
			exit(EXIT_FAILURE);
		}

		if (pid == 0)
		{
			_exit(0);
		}
		else
		{
			wait(NULL);
		}
	}

	return 0;
}







