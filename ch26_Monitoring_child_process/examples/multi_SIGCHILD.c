#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <time.h>
#include <stdlib.h>
#include "print_wait_status.h"


static volatile int numLiveChildren = 0;

static void printTime(void)
{
	time_t t;
	struct tm *tm_info;
	char buf[16];

	time(&t);
	tm_info = localtime(&t);
	strftime(buf, sizeof(buf), "%H:%M:%S", tm_info);
	printf("%s", buf);
}

static void sigchldHandler(int sig)
{
	(void) sig;
	
	int status;
	int savedErrno;
	pid_t childPid;

	savedErrno = errno;

	printTime();
	printf("  handler: Caught SIGCHLD\n");

	while ((childPid = waitpid(-1, &status, WNOHANG)) > 0)
	{
		printTime();
		printf(" handler: Reaped child %ld - ", (long) childPid);
		printWaitStatus(NULL, status);
		numLiveChildren--;
	}

	if (childPid == -1 && errno != ECHILD)
	{
		perror("waitpid");
	}

	sleep(1);

	printTime();
	printf(" handler: returning\n");

	errno = savedErrno;
}



int main(int argc, char *argv[])
{
	int j;
	int sigCnt;
	sigset_t blockMask;
	sigset_t emptyMask;
	struct sigaction sa;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s child-sleep-time...\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	setbuf(stdout, NULL);

	sigCnt = 0;
	numLiveChildren = argc - 1;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = sigchldHandler;

	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&blockMask);
	sigaddset(&blockMask, SIGCHLD);
	if (sigprocmask(SIG_SETMASK, &blockMask, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	for (j = 1; j < argc; j++)
	{
		switch (fork())
		{
			case -1:
				perror("fork");
				exit(EXIT_FAILURE);

			case 0:
				sleep(atoi(argv[j]));
				printTime();
				printf(" Child %d (PID=%ld) exiting\n", j, (long) getpid());
				_exit(EXIT_SUCCESS);

			default:
				break;
		}
	}

	sigemptyset(&emptyMask);

	while (numLiveChildren > 0)
	{
		if (sigsuspend(&emptyMask) == -1 && errno != EINTR)
		{
			perror("sigsuspend");
			exit(EXIT_FAILURE);
		}

		sigCnt++;
	}

	printTime();
	printf(" All %d children have terminated; SIGCHLD was caught %d times\n",
			argc - 1, sigCnt);

	exit(EXIT_SUCCESS);
}

