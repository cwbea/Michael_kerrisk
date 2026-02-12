#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/syscall.h>

static void sigcont_handler(int signal_number)
{
	printf("SIGCONT handler called: Process resumed!\n");
}

int main(void)
{
	struct sigaction action;
	sigset_t signal_set;

	action.sa_handler = sigcont_handler;
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0;

	if (sigaction(SIGCONT, &action, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}


	sigemptyset(&signal_set);
	sigaddset(&signal_set, SIGCONT);
	if (sigprocmask(SIG_BLOCK, &signal_set, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	printf("Process PID: %d\n", getpid());
	printf("SIGCONT is currently BLOCKED.\n");
	printf("Stop the process with ctrl+Z, then resume with 'fg' or"
			" 'kill -CONT %d'\n", getpid());


	for (int i = 0; i < 20; i++)
	{
		printf("Working... (iteration %d)\n", i + 1);
		sleep(1);
	}

	printf("Now unblocking SIGCONT...\n");
	if (sigprocmask(SIG_UNBLOCK, &signal_set, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	printf("Waiting for pending SIGCONT to be delivered (if any) ...\n");
	sleep(5);

	printf("Exiting program.\n");
	return 0;
}



