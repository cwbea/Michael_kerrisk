#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

static int signalCount[NSIG];

static volatile sig_atomic_t gotSigint = 0;

static void signalHandler(int sig)
{
	if (sig == SIGINT)
	{
		gotSigint = 1;
	}
	
	signalCount[sig]++;
}


int main(int argc, char *argv[])
{
	int n;
	int numSecs;
	struct sigaction sa;
	sigset_t pendingMask;
	sigset_t blockingMask;
	sigset_t emptyMask;

	printf("%s: PID is %ld\n", argv[0], (long) getpid());

	sa.sa_handler = signalHandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;

	for (n = 1; n < NSIG; n++)
	{
		if (sigaction(n, &sa, NULL) == -1)
		{
			continue;
		}
	}

	if (argc > 1)
	{
		numSecs = (int) strtol(argv[1], NULL, 10);

		sigfillset(&blockingMask);
		if (sigprocmask(SIG_SETMASK, &blockingMask, NULL) == -1)
		{
			perror("sigprocmask");
			exit(EXIT_FAILURE);
		}

		printf("%s: sleeping for %d seconds\n", argv[0], numSecs);
		sleep(numSecs);

		if (sigpending(&pendingMask) == -1)
		{
			perror("sigpending");
			exit(EXIT_FAILURE);
		}

		printf("%s: pending signals are:\n", argv[0]);
		for (n = 1; n < NSIG; n++)
		{
			if (sigismember(&pendingMask, n))
			{
				printf("\tSignal %d is pending\n", n);
			}
		}

		struct sigaction saIgnore;
		saIgnore.sa_handler = SIG_IGN;
		sigemptyset(&saIgnore.sa_mask);
		saIgnore.sa_flags = 0;

		if (sigaction(SIGUSR1, &saIgnore, NULL) == -1)
		{
			perror("sigaction");
			exit(EXIT_FAILURE);
		}

		printf("Changed SIGUSR1 disposition to SIG_IGN\n");

		sigemptyset(&emptyMask);
		if (sigprocmask(SIG_SETMASK, &emptyMask, NULL) == -1)
		{
			perror("sigprocmask");
			exit(EXIT_FAILURE);
		}
	}

	while (!gotSigint)
		continue;

	
	for (n = 1; n < NSIG; n++)
	{
		if (signalCount[n] != 0)
		{
			printf("%s: signal %d caught %d time%s\n",
					argv[0], n, signalCount[n],
					(signalCount[n] == 1) ? "" : "s");
		}
	}

	exit(EXIT_SUCCESS);
}
		


