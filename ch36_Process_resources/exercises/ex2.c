#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s command [args...]\n", argv[0]);
		return EXIT_FAILURE;
	}
	
	pid_t pid = fork();

	if (pid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		execvp(argv[1], &argv[1]);
		perror("execvp");
		_exit(EXIT_FAILURE);
	}

	else
	{
		int status;
		waitpid(pid, &status, 0);

		struct rusage usage;
		if (getrusage(RUSAGE_CHILDREN, &usage) == -1)
		{
			perror("getrusage children");
			exit(EXIT_FAILURE);
		}

		printf("User CPU time: %ld.%06ld seconds\n",
				usage.ru_utime.tv_sec, usage.ru_utime.tv_usec);
		printf("System CPU time: %ld.%06ld seconds\n",
				usage.ru_stime.tv_sec, usage.ru_stime.tv_usec);
	}

	return EXIT_SUCCESS;
}


