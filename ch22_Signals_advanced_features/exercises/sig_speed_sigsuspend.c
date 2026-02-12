#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

static void handler(int sig)
{
	//do nothing, just catch signal
}

#define TESTSIG SIGUSR1

int main(int argc, char *argv[])
{
	if (argc != 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s num-sigs\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int numSigs = atoi(argv[1]);
	if (numSigs <= 0)
	{
		fprintf(stderr, "num-sigs must be > 0\n");
		exit(EXIT_FAILURE);
	}

	struct sigaction sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handler;

	if (sigaction(TESTSIG, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
	
	sigset_t blockedMask, emptyMask;

	sigemptyset(&blockedMask);
	sigaddset(&blockedMask, TESTSIG);

	if (sigprocmask(SIG_SETMASK, &blockedMask, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&emptyMask);

	pid_t childPid = fork();

	switch (childPid)
	{
		case -1:
			perror("fork");
			exit(EXIT_FAILURE);

		case 0:
			for (int scnt = 0; scnt = numSigs; scnt++)
			{
				if (kill(getpid(), TESTSIG) == -1)
				{
					perror("kill to parent failed");
					exit(EXIT_FAILURE);
				}

				if (sigsuspend(&emptyMask) == -1 && errno != EINTR)
				{
					perror("sigsuspend failed in child");
					exit(EXIT_FAILURE);
				}
			}

			exit(EXIT_SUCCESS);

		default:
			for (int scnt = 0; scnt < numSigs; scnt++)
			{
				if (sigsuspend(&emptyMask) == -1 && errno != EINTR)
				{
					perror("sigsuspend failed in parent");
					exit(EXIT_FAILURE);
				}

				if (kill(childPid, TESTSIG) == -1)
				{
					perror("kill to child failed");
					exit(EXIT_FAILURE);
				}
			}

			exit(EXIT_SUCCESS);
	}
}




