#include <sys/timerfd.h>
#include <time.h>
#include <stdint.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct timer_settings
{
	struct timespec firstExpiration;
	struct timespec repeatInterval;
};

void parse_timer_string(const char *str, struct timer_settings *settings)
{
	char *separator, *tmp;

	settings->firstExpiration.tv_sec = 0;
	settings->firstExpiration.tv_nsec = 0;
	settings->repeatInterval.tv_sec = 0;
	settings->repeatInterval.tv_nsec = 0;

	separator = strchr(str, ':');

	char firstPart[64];

	if (separator)
	{
		strncpy(firstPart, str, separator - str);
		firstPart[separator - str] = '\0';
	}

	tmp = strchr(firstPart, '/');
	if (tmp)
	{
		*tmp = '\0';
		settings->firstExpiration.tv_sec = strtol(firstPart, NULL, 10);
		settings->firstExpiration.tv_nsec = strtol(tmp + 1, NULL, 10);
	}
	else
	{
		settings->firstExpiration.tv_sec = strtol(firstPart, NULL, 10);
		settings->firstExpiration.tv_nsec = 0;
	}

	if (separator)
	{
		tmp = strchr(separator + 1, '/');
		if (tmp)
		{
			*tmp = '\0';
			settings->repeatInterval.tv_sec = strtol(separator + 1, NULL, 10);
			settings->repeatInterval.tv_nsec = strtol(tmp + 1, NULL, 10);
		}
		else
		{
			settings->repeatInterval.tv_sec = strtol(separator + 1, NULL, 10);
			settings->repeatInterval.tv_nsec = 0;
		}
	}
}


void fatal_error(const char *message)
{
	perror(message);
	exit(EXIT_FAILURE);
}

int string_to_positive_int(const char *str, const char *name)
{
	char *endptr;
	long val = strtol(str, &endptr, 10);

	if (*endptr != '\0' || val <= 0)
	{
		fprintf(stderr, "%s must be a positive integer\n", name);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}


int main(int argc, char *argv[])
{
	struct timer_settings timerConfig;
	struct timespec startTime;
	struct timespec currentTime;
	int maxExpirations;
	int timerFileDescriptor;
	int elapsedSeconds;
	int elapsedNanoseconds;
	uint64_t expirationsRead;
	uint64_t totalExpirations;
	ssize_t bytesRead;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s secs[/nsecs][:int-secs[/int-nsecs]] [max-exp]\n",
				argv[0]);
		exit(EXIT_FAILURE);
	}

	parse_timer_string(argv[1], &timerConfig);

	maxExpirations = (argc > 2) ? string_to_positive_int(argv[2], "max-exp") : 1;

	timerFileDescriptor = timerfd_create(CLOCK_REALTIME, 0);
	if (timerFileDescriptor == -1)
		fatal_error("timerfd_create");

	struct itimerspec kernelTimer;
	kernelTimer.it_value = timerConfig.firstExpiration;
	kernelTimer.it_interval = timerConfig.repeatInterval;

	if (timerfd_settime(timerFileDescriptor, 0, &kernelTimer, NULL) == -1)
		fatal_error("timerfd_settime");

	if (clock_gettime(CLOCK_MONOTONIC, &startTime) == -1)
		fatal_error("clock_gettime");

	totalExpirations = 0;

	while (totalExpirations < (uint64_t)maxExpirations)
	{
		bytesRead = read(timerFileDescriptor, &expirationsRead, sizeof(uint64_t));
		if (bytesRead != sizeof(uint64_t))
			fatal_error("read");

		totalExpirations += expirationsRead;

		if (clock_gettime(CLOCK_MONOTONIC, &currentTime) == -1)
			fatal_error("clock_gettime");

		elapsedSeconds = currentTime.tv_sec - startTime.tv_sec;
		elapsedNanoseconds = currentTime.tv_nsec - startTime.tv_nsec;

		if (elapsedNanoseconds < 0)
		{
			elapsedSeconds--;
			elapsedNanoseconds += 1000000000;
		}

		printf("%d.%03d: expirations read: %llu; total=%llu\n",
				elapsedSeconds,
				(elapsedNanoseconds + 500000) / 1000000,
				(unsigned long long)expirationsRead,
				(unsigned long long)totalExpirations);
	}

	return 0;
}
		


