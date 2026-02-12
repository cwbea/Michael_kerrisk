#include <signal.h>
#include <sys/time.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static volatile sig_atomic_t alarmReceived = 0;

static void displayTimes(const char *label, int includeTimerInfo)
{
	struct itimerval currentTimer;
	static struct timeval startTime;
	struct timeval nowTime;
	static int callCount = 0;

	if (callCount == 0)
	{
		if (gettimeofday(&startTime, NULL) == -1)
		{
			perror("gettimeofday failed");
			exit(EXIT_FAILURE);
		}
	}

	if (callCount % 20 == 0)
	{
		printf("\n-7s %s %s %s %s\n", "label", "Elapsed", "Value", "Interval");
	}

	if (gettimeofday(&nowTime, NULL) == -1)
	{
		perror("gettimeofday failed");
		exit(EXIT_FAILURE);
	}

	printf("%-7s %6.2f", label,
			(nowTime.tv_sec - startTime.tv_sec) +
			(nowTime.tv_usec - startTime.tv_usec) / 1000000.0);

	if (includeTimerInfo)
	{
		if (getitimer(ITIMER_REAL, &currentTimer) == -1)
		{
			perror("getitimer failed");
			exit(EXIT_FAILURE);
		}

		printf("  %6.2f %6.2f",
				currentTimer.it_value.tv_sec +
				currentTimer.it_value.tv_usec / 1000000.0,
				currentTimer.it_interval.tv_sec +
				currentTimer.it_interval.tv_usec / 1000000.0);
	}

	printf("\n");
	callCount++;
}


	
static void sigalrmHandler(int signalNumber)
{
	alarmReceived = 1;
}


int main(int argc, char *argv[])
{
	struct itimerval timerSpec;
	clock_t prevClock;
	int maxAlarms;
	int alarmCount;
	struct sigaction sa;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr,
			"Usage: %s [secs [usecs [int-secs [int-usecs]]]]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	alarmCount = 0;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = sigalrmHandler;
	if (sigaction(SIGALRM, &sa, NULL) == -1)
	{
		perror("sigaction failed");
		exit(EXIT_FAILURE);
	}

	timerSpec.it_value.tv_sec = (argc > 1) ? atol(argv[1]) : 2;
	timerSpec.it_value.tv_usec = (argc > 2) ? atol(argv[2]) : 0;
	timerSpec.it_interval.tv_sec = (argc > 3) ? atol(argv[3]) : 0;
	timerSpec.it_interval.tv_usec = (argc > 4) ? atol(argv[4]) : 0;

	maxAlarms = (timerSpec.it_interval.tv_sec == 0 &&
			timerSpec.it_interval.tv_usec == 0) ? 1 : 3;

	displayTimes("START:", 0);

	if (setitimer(ITIMER_REAL, &timerSpec, 0) == -1)
	{
		perror("setitimer failed");
		exit(EXIT_FAILURE);
	}

	prevClock = clock();

	for (;;)
	{
		while (((clock() - prevClock) * 10 / CLOCKS_PER_SEC) < 5)
		{
			if (alarmReceived)
			{
				alarmReceived = 0;
				displayTimes("ALARM:", 1);

				alarmCount++;

				if (alarmCount >= maxAlarms)
				{
					printf("That's all folks\n");
					exit(EXIT_SUCCESS);
				}
			}
		}

		prevClock = clock();

		displayTimes("Main:", 1);
	}
}



	


