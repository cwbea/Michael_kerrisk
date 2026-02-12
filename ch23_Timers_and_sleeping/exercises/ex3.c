#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>

static void handler(int sig, siginfo_t *si, void *uc)
{
	(void)uc;
	printf("Caught signal %d (SIGALRM). Timer ID (sival_int) = %d\n",
			sig, si->si_value.sival_int);
}

int main(void)
{
	struct sigaction sa;
	timer_t tid1, tid2;
	struct itimerspec its;

	sa.sa_flags = SA_SIGINFO;
	sa.sa_sigaction = handler;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGALRM, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	if (timer_create(CLOCK_REALTIME, NULL, &tid1) == -1)
	{
		perror("timer_create NULL");
		exit(EXIT_FAILURE);
	}

	struct sigevent sev;
	sev.sigev_notify = SIGEV_SIGNAL;
	sev.sigev_signo = SIGALRM;
	sev.sigev_value.sival_int = (int)tid2;
	if (timer_create(CLOCK_REALTIME, &sev, &tid2) == -1)
	{
		perror("timer_create explicit");
		exit(EXIT_FAILURE);
	}

	its.it_value.tv_sec = 2;
	its.it_value.tv_nsec = 0;
	its.it_interval.tv_sec = 0;
	its.it_interval.tv_nsec = 0;

	if (timer_settime(tid1, 0, &its, NULL) == -1)
	{
		perror("tier_settime tid1");
		exit(EXIT_FAILURE);
	}

	if (timer_settime(tid2, 0, &its, NULL) == -1)
	{
		perror("timer_settime tid2");
		exit(EXIT_FAILURE);
	}

	printf("Waiting for timers to expire..\n");

	sleep(5);

	return 0;
}

	




	




