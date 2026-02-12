#define _XOPEN_SOURCE 500

#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

static void handler(int sig)
{
	//its presence makes the signal caught
	printf("Process %ld caught signal %d\n", (long)getpid(), sig);
}

int main(int argc, char *argv[])
{
	pid_t childPid;
	struct sigaction sa;

	setbuf(stdout, NULL);

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handler;

	if (sigaction(SIGHUP, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
	
	childPid = fork();

	if (childPid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (childPid == 0 && argc > 1)
	{
		if (setpgid(0, 0) == -1)
		{
			perror("setpgid");
			exit(EXIT_FAILURE);
		}
	}

	printf("PID=%ld; PPID=%ld; PGID=%ld; SID=%ld\n",
			(long) getpid(), (long) getppid(), (long) getpgrp,
			(long) getsid(0));

	alarm(60);

	for (;;)
	{
		pause();

		printf("%ld: caught SIGHUP\n", (long) getpid());
	}
}


