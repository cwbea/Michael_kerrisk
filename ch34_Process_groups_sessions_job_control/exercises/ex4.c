#define _GNU_SOURCE
#include <string.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

static void handler(int sig)
{
	printf("PID %ld: caught signal %2d (%s)\n", (long) getpid(), sig,
			strsignal(sig));
}

int main(int argc, char *argv[])
{
	pid_t parentPid;
	pid_t childPid;
	int j;
	struct sigaction sa;

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s {d|s...\n", argv[0]);
		fprintf(stderr, " d = child runs in a different process group\n");
		fprintf(stderr, " s = child runs in the same process group as parent"
				"\n");
		exit(EXIT_FAILURE);
	}

	setbuf(stdout, NULL);

	parentPid = getpid();
	printf("PID of parent process is: %ld\n", (long) parentPid);

	printf("Foreground process group ID is: %ld\n", tcgetpgrp(STDIN_FILENO));

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handler;
	if (sigaction(SIGHUP, &sa, NULL) == -1)
	{
		perror("sigaction (parent)");
		exit(EXIT_FAILURE);
	}

	for (j = 1; j < argc; j++)
	{
		childPid = fork();

		if (childPid == -1)
		{
			perror("fork");
			exit(EXIT_FAILURE);
		}

		if (childPid == 0)
		{
			if (argv[j][0] == 'd')
			{
				if (setpgid(0, 0) == -1)
				{
					perror("setpgid");
					exit(EXIT_FAILURE);
				}
			}

			sigemptyset(&sa.sa_mask);
			sa.sa_flags = 0;
			sa.sa_handler = handler;
			if (sigaction(SIGHUP, &sa, NULL) == -1)
			{
				perror("sigaction (child)");
				exit(EXIT_FAILURE);
			}

			break;
		}
	}

	//All processes (parent and children) run this part
	alarm(60);

	printf("PID=%ld PGID=%ld\n", (long) getpid(), (long) getpgrp());

	//Each process just waits for signals
	for (;;)
	{
		pause();
	}

	return 0;
}




	


