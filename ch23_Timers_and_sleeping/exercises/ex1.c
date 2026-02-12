#include <sys/time.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>

unsigned int my_alarm(unsigned int seconds)
{
	struct itimerval new_timer, old_timer;

	new_timer.it_value.tv_sec = seconds;
	new_timer.it_value.tv_usec = 0;

	new_timer.it_interval.tv_sec = 0;
	new_timer.it_interval.tv_usec = 0;

	if (setitimer(ITIMER_REAL, &new_timer, &old_timer) == -1)
	{
		perror("setitimer");
		return 0;
	}

	return old_timer.it_value.tv_sec;
}

void sigalrm_handler(int sig)
{
	printf("SIGALRM received!\n");
}



int main()
{
	signal(SIGALRM, sigalrm_handler);

	printf("Setting alarm for 3 seconds...\n");
	my_alarm(3);

	pause();

	printf("Done!\n");
	return 0;
}
