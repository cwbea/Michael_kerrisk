#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <time.h>
#include <signal.h>

void exitWithError(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void exitWithErrorCode(int errCode, const char *msg)
{
	fprintf(stderr, "%s: %s\n", msg, strerror(errCode));
	exit(EXIT_FAILURE);
}

int main(void)
{
	struct timespec targetTime;
	int sleepStatus;

	if (clock_gettime(CLOCK_REALTIME, &targetTime) == -1)
	{
		exitWithError("clock_gettime failed");
	}

	targetTime.tv_sec += 20;

	sleepStatus = clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &targetTime, NULL);

	if (sleepStatus != 0)
	{
		if (sleepStatus == EINTR)
		{
			printf("Sleep was interrupted early by a signal!\n");
		}
		else
		{
			exitWithErrorCode(sleepStatus, "clock_nanosleep failed");
		}
	}
	else
	{
		printf("Successfully slept for 20 seconds using absolute time!\n");
	}

	return 0;
}
