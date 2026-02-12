#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <signal.h>

static void handler(int sig)
{
	printf("Child (PID=%ld): caught signal %d (%s)\n",
			(long)getpid(), sig, strsignal(sig));

	fflush(stdout);
}

int main(void)
{
	pid_t childPid;

	printf("Parent: PID=%ld, PGID=%ld\n", (long)getpid(), (long)getpgrp());

	childPid = fork();

	if (childPid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}
	
	if (childPid == 0)
	{
		if (setpgid(0, 0) == -1)
		{
			perror("setpgid");
			exit(EXIT_FAILURE);
		}

		printf("child: PID=%ld, PGID=%ld, (will become orphaned soon)\n",
			       (long)getpid(), (long)getpgrp());

		//parent has time to exit and orphan the child
		sleep(2);

		//case 1: Default disposition

		printf("\n[Case 1] No handler installed (default disposition)\n");
		printf("Child: sending SIGTSTP to self...\n");

		if (kill(getpid(), SIGTSTP) == -1)
		{
			perror("kill(SIGTSTP)");
		}

		printf("Child: still running! (SIGTSTP was discareded)\n");


		//case 2: with a handler installed
		printf("\n[case 2] Installing handler for SIGTSTP\n");

		struct sigaction sa;
		sa.sa_handler = handler;
		sigemptyset(&sa.sa_mask);
		sa.sa_flags = 0;

		if (sigaction(SIGTSTP, &sa, NULL) == -1)
		{
			perror("sigaction");
			exit(EXIT_FAILURE);
		}

		printf("Child: sending SIGTSTP to self again...\n");
		if (kill(getpid(), SIGTSTP) == -1)
		{
			perror("kill(SIGTSTP)");
		}

		//pause forever to keep child alive for testing
		for (;;)
			pause();
			
		
		exit(EXIT_SUCCESS);
	}

	else
	{
		printf("Parent: exiting now, orphaning the child process group...\n");
		exit(EXIT_SUCCESS);
	}

	return 0;
}


		



