#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main(void)
{
	pid_t child = fork();
	if (child == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (child == 0)
	{
		printf("Child process running (PID=%d, PGID=%d)\n", getpid(), getpgrp());

		while (1)
		{
			printf("Child (PID=%d) is alive...\n", getpid());
			sleep(2);
		}

		exit(EXIT_SUCCESS);
	}

	else
	{
		printf("Parent process (PID=%d, PGID=%d)\n", getpid(), getpgrp());
		sleep(5);

		printf("Parent sending SIGTERM to process group %d\n", getpgrp());
		if (killpg(getpgrp(), SIGTERM) == -1)
		{
			perror("killpg");
			exit(EXIT_FAILURE);
		}

		printf("Signal sent to process group %d\n", getpgrp());
		
	}

	return 0;
}
