#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <errno.h>

static volatile sig_atomic_t gotSigquit = 0;

static void signalHandler(int sig)
{
	printf("Caught signal %d (%s)\n", sig, strsignal(sig));

	if (sig == SIGQUIT)
		gotSigquit = 1;
}

int main(void)
{
	int loopCounter;
	time_t startTime;
	sigset_t oldMask;
	sigset_t newMask;
	struct sigaction sa;
	
	fprintf(stdout, "Initial signal mask is (not shown here, but normally empty.");

	sigemptyset(&newMask);
	sigaddset(&newMask, SIGINT);
	sigaddset(&newMask, SIGQUIT);

	if (sigprocmask(SIG_BLOCK, &newMask, &oldMask) == -1)
	{
		perror("sigprocmask - SIG_BLOCK");
		exit(EXIT_FAILURE);
	}


	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = signalHandler;

	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction SIGINT");
		exit(EXIT_FAILURE);
	}

	if (sigaction(SIGQUIT, &sa, NULL) == -1)
	{
		perror("sigaction SIGQUIT");
		exit(EXIT_FAILURE);
	}
	

	for (loopCounter = 1; !gotSigquit; loopCounter++)
	{
		printf("= = = LOOP %d = = = \n", loopCounter);

		fprintf(stdout, "Starting critical section: SIGINT and SIGQUIT are blocked.\n");

		startTime = time(NULL);
		while (time(NULL) < startTime + 4)
			continue;

		fprintf(stdout, "Before sigsuspend() - check pending signals (not shown).\n");

		if (sigsuspend(&oldMask) == -1 && errno != EINTR)
		{
			perror("sigsuspend");
			exit(EXIT_FAILURE);
		}
	}

	
	if (sigprocmask(SIG_SETMASK, &oldMask, NULL) == -1)
	{
		perror("sigprocmask - SIG_SETMASK");
		exit(EXIT_FAILURE);
	}

	fprintf(stdout, "= = = Exited loop\nRestored original signal mask.\n");

	exit(EXIT_SUCCESS);
}

