#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <errno.h>

#define TIMER_SIGNAL SIGRTMAX

static void parse_time(const char *arg, struct itimerspec *ts)
{
	memset(ts, 0, sizeof(*ts));

	char *colon = strchr(arg, ':');

	if (colon == NULL)
	{
		ts->it_value.tv_sec = atoi(arg);
		ts->it_interval.tv_sec = 0;
	}
	else
	{
		*colon = '\0';
		ts->it_value.tv_sec = atoi(arg);
		ts->it_interval.tv_sec = atoi(colon+1);
	}
}


int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s secs[:interval] ...\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	timer_t *timer_list = calloc(argc - 1, sizeof(timer_t));
	if (timer_list == NULL)
	{
		perror("calloc failed");
		exit(EXIT_FAILURE);
	}

	//sigprocmask
	sigset_t blockset;
	sigemptyset(&blockset);
	sigaddset(&blockset, TIMER_SIGNAL);
	if (sigprocmask(SIG_SETMASK, &blockset, NULL) == -1) 
	{ 
		if (errno == EFAULT || errno == EINVAL)
		{
			perror("sigprocmask");
			exit(EXIT_FAILURE);
		}
	}

	struct sigevent sev;
	sev.sigev_notify = SIGEV_SIGNAL;
	sev.sigev_signo = TIMER_SIGNAL;

	for (int j = 0; j < argc - 1; j++)
	{
		struct itimerspec ts;
		parse_time(argv[j + 1], &ts);

		sev.sigev_value.sival_ptr = &timer_list[j];

		if (timer_create(CLOCK_REALTIME, &sev, &timer_list[j]) == -1)
		{
			perror("timer_create failed");
			exit(EXIT_FAILURE);
		}

		if (timer_settime(timer_list[j], 0, &ts, NULL) == -1)
		{
			perror("timer_settime failed");
			exit(EXIT_FAILURE);
		}

		printf("Created Timer ID=%ld, start=%ld sec, interval=%ld sec\n",
				(long)timer_list[j],
				(long)ts.it_value.tv_sec,
				(long)ts.it_interval.tv_sec);
	}

	for (;;)
	{
		siginfo_t info;

		int sig = sigwaitinfo(&blockset, &info);
		if (sig == -1)
		{
			perror("sigwaitinfo failed");
			exit(EXIT_FAILURE);
		}

		printf("Caught signal %d from timer ID=%ld\n",
				sig, (long) *(timer_t)info.si_value.sival_ptr);
	}

	free(timer_list);
	return 0;
}



