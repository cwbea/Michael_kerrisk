#define _POSIX_C_SOURCE 199309

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <signal.h>
#include <errno.h>

static void sigintHandler(int signalNumber)
{
	(void) signalNumber;
	return; //just return immediately, so nanosleep() is interrupted
}

int main(int argc, char *argv[])
{
	struct timeval startTime, endTime;
	struct timespec requestTime, remainingTime;
	struct sigaction action;
	int sleepResult;

	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <secs> <nanosecs>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	requestTime.tv_sec = strtol(argv[1], NULL, 10);
	requestTime.tv_nsec = strtol(argv[2], NULL, 10);

	sigemptyset(&action.sa_mask);
	action.sa_flags = 0;
	action.sa_handler = sigintHandler;

	if (sigaction(SIGINT, &action, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	if (gettimeofday(&startTime, NULL) == -1)
	{
		perror("gettimeofday");
		exit(EXIT_FAILURE);
	}

	for (;;)
	{
		sleepResult = nanosleep(&requestTime, &remainingTime);

		if (sleepResult == -1 && errno != EINTR)
		{
			perror("nanosleep");
			exit(EXIT_FAILURE);
		}

		if (gettimeofday(&endTime, NULL) == -1)
		{
			perror("gettimeofday");
			exit(EXIT_FAILURE);
		}

		double elapsed = (endTime.tv_sec - startTime.tv_sec) +
			(endTime.tv_usec - startTime.tv_usec) / 1000000.0;

		printf("Slept for: %9.6f secs\n", elapsed);

		if (sleepResult == 0)
		{
			break;
		}

		printf("Remaining: %2ld.%09ld\n",
				(long) remainingTime.tv_sec, remainingTime.tv_nsec);

		requestTime = remainingTime;
	}

	printf("Sleep complete\n");
	exit(EXIT_SUCCESS);
}


	



