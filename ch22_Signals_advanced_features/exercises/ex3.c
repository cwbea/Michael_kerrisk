#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <stdio.h>

#define TEST_SIGNAL SIGUSR1

static void signalHandler(int signalNumber)
{
	//empty - to allow sigsuspend to return
}

int main(int argc, char *argv[])
{
	if (argc != 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s num-signals\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int totalSignals = atoi(argv[1]);
	if (totalSignals <= 0)
	{
		fprintf(stderr, "num-signals must be > 0)\n");
		exit(EXIT_FAILURE);
	}

	struct sigaction sa;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = signalHandler;

	if (sigaction(TEST_SIGNAL, &sa, NULL) == -1)
	{
		perror("sigaction failed");
		exit(EXIT_FAILURE);
	}

	sigset_t blockedMask, emptyMask;

	sigemptyset(&blockedMask);
	sigaddset(&blockedMask, TEST_SIGNAL);
	if (sigprocmask(SIG_SETMASK, &blockedMask, NULL) == -1)
	{
		perror("sigprocmask failed");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&emptyMask);

	//Record start time
	struct timespec startTime, endTime;
	if (clock_gettime(CLOCK_MONOTONIC, &startTime) == -1)
	{
		perror("clock_gettime start fialed");
		exit(EXIT_FAILURE);
	}

	pid_t childPid = fork();
	if (childPid == -1)
	{
		perror("fork failed");
		exit(EXIT_FAILURE);
	}

	if (childPid == 0)
	{
		for (int signalCounter = 0; signalCounter < totalSignals; signalCounter++)
		{
			if (kill(getppid(), TEST_SIGNAL) == -1)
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
	}

	else
	{
		for (int signalCounter = 0; signalCounter < totalSignals; signalCounter++)
		{
			if (sigsuspend(&emptyMask) == -1 && errno != EINTR)
			{
				perror("sigsuspend failed in parent");
				exit(EXIT_FAILURE);
			}

			if (kill(childPid, TEST_SIGNAL) == -1)
			{
				perror("kill to child failed");
				exit(EXIT_FAILURE);
			}
		}

		//Record end time
		if (clock_gettime(CLOCK_MONOTONIC, &endTime) == -1)
		{
			perror("clock_gettime end failed");
			exit(EXIT_FAILURE);
		}

		//calculate elapsed time
		long seconds = endTime.tv_sec - startTime.tv_sec;
		long nanoseconds = endTime.tv_nsec - endTime.tv_nsec;
		if (nanoseconds < 0)
		{
			seconds -= 1;
			nanoseconds += 1000000000;
		}

		double elapsed = seconds + nanoseconds / 1e9;

		printf("Exchanged %d  signals in %.3f seconds\n", totalSignals, elapsed);
		printf("Average time per signal: %.3f microseconds\n",
				(elapsed / totalSignals) * 1e6);

		exit(EXIT_SUCCESS);
	}
}


		

