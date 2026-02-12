#define _GNU_SOURCE

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void signal_handler(int signal_number)
{
	printf("Handler: received signal %d\n", signal_number);
}

int main(void)
{
	struct sigaction action;
	sigset_t block_set;

	action.sa_handler = signal_handler;
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0;

	for (int sig = 1; sig < NSIG; sig++)
	{
		if (sigaction(sig, &action, NULL) == -1)
		{
			//ignoring errors for signals we cant catch like SIGKILL and SIGSTOP
		}
	}

	sigfillset(&block_set);
	if (sigprocmask(SIG_SETMASK, &block_set, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	printf("Process PID: %d\n", getpid());
	printf("All signals are now BLOCKED.\n");
	printf("Send some signals (e.g `kill -USR1 %d`, `kill -USR2 %d`, `kill -RTMIN+1 %d`).\n",
			getpid(), getpid(), getpid());

	printf("You have 20 seconds to send signals....\n");

	sleep(20);

	printf("Unblocking all signals now...\n");
	if (sigprocmask(SIG_UNBLOCK, &block_set, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	printf("Waiting 5 seconds to process pending signals...\n");
	sleep(5);

	printf("program finished.\n");
	return 0;
}





