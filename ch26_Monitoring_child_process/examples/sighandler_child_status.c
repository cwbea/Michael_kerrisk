#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <string.h>

void handler(int sig)
{
	printf("Child caught signal %d (%s), performing cleanup...\n",
			sig, strsignal(sig));

	signal(sig, SIG_DFL);

	raise(sig);
}

int main(void)
{
	pid_t childPid;
	int status;

	childPid = fork();

	if (childPid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (childPid == 0)
	{
		printf("Child PID %ld started\n", (long)getpid());

		if (signal(SIGTERM, handler) == SIG_ERR)
		{
			perror("signal");
			exit(EXIT_FAILURE);
		}

		printf("Child sleeping for 3 seconds...\n");
		sleep(3);

		printf("Child waiting indefinitely...\n");
		for (;;)
		{
			pause();
		}

		exit(EXIT_FAILURE);
	}

	else
	{
		printf("Parent PID %ld, child PID %ld\n",
				(long)getpid(), (long)childPid);

		sleep(1);

		printf("Parent sending SIGTERM to child...\n");
		if (kill(childPid, SIGTERM) == -1)
		{
			perror("kill");
			exit(EXIT_FAILURE);
		}

		if (waitpid(childPid, &status, 0) == -1)
		{
			perror("waitpid");
			exit(EXIT_FAILURE);
		}

		if (WIFSIGNALED(status))
		{
			printf("Child terminated due to signal %d (%s)\n",
					WTERMSIG(status), strsignal(WTERMSIG(status)));
		}

		else if (WIFEXITED(status))
		{
			printf("Child exited normally with status %d\n",
					WEXITSTATUS(status));
		}
		else
		{
			printf("Child terminated in an unexpected way (status=%x)\n", 
					(unsigned int)status);
		}
	}

	return 0;
}
