#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

static volatile int handlerSleepTime;
static volatile int signalCount = 0;
static volatile int stopProgram = 0;

static void siginfoHandler(int sig, siginfo_t *info, void *context)
{
	(void)context;

	if (sig == SIGINT || sig == SIGTERM)
	{
		stopProgram = 1;
		return;
	}

	signalCount++;

	printf("Caught signal %d\n", sig);
	printf("   si_signo=%d, si_code-%d (", info->si_signo, info->si_code);

	if (info->si_code == SI_USER)
	{
		printf("SI_USER");
	}
	
	else if (info->si_code == SI_QUEUE)
	{
		printf("SI_QUEUE");
	}

	else
	{
		printf("other");
	}

	printf(")\n");

	printf(	   " si_pid=%ld, si_uid=%ld\n",
			(long) info->si_pid, (long) info->si_uid);

	sleep(handlerSleepTime);
}


int main(int argc, char *argv[])
{
	struct sigaction sa;
	int sig;
	sigset_t prevMask, blockMask;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s [block-time [handler-sleep-time]]\n",
				argv[0]);

		exit(EXIT_FAILURE);
	}

	printf("%s: PID is %ld\n", argv[0], (long) getpid());

	handlerSleepTime = (argc > 2) ? atoi(argv[2]) : 1;

	sa.sa_sigaction = siginfoHandler;

	sa.sa_flags = SA_SIGINFO;

	sigfillset(&sa.sa_mask);

	for (sig = 1; sig < NSIG; sig++)
	{
		if (sig != SIGSTOP && sig != SIGQUIT)
		{
			sigaction(sig, &sa, NULL);
		}
	}

	if (argc > 1)
	{
		sigfillset(&blockMask);

		sigdelset(&blockMask, SIGINT);
		sigdelset(&blockMask, SIGTERM);

		if (sigprocmask(SIG_SETMASK, &blockMask, &prevMask) == -1)
		{
			perror("sigprocmask");
			exit(EXIT_FAILURE);
		}

		printf("%s: signals blocked - sleeping %s seconds\n",
				argv[0], argv[1]);

		sleep(atoi(argv[1]));
		printf("%s: s;eep complete\n", argv[0]);

		if (sigprocmask(SIG_SETMASK, &prevMask, NULL) == -1)
		{
			perror("sigprocmask");
			exit(EXIT_FAILURE);
		}
	}

	while (!stopProgram)
	{
		pause();
	}

	printf("Exiting. Total signals received: %d\n", signalCount);

	return 0;
}


