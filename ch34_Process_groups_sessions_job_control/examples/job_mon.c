#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

static int cmdNum;

static void handler(int sig)
{
	if (getpid() == getpgrp())
	{
		fprintf(stderr, "Terminal FG process group: %ld\n",
				(long) tcgetpgrp(STDERR_FILENO));
	}

	fprintf(stderr, "Process %ld (s=cmdNum=%d) received signal %d (%s)\n",
			(long) getpid(), cmdNum, sig, strsignal(sig));

	if (sig == SIGTSTP)
		raise(SIGSTOP);
}

int main(void)
{
	struct sigaction sa;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = handler;

	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction SIGINT");
		exit(EXIT_FAILURE);
	}

	if (sigaction(SIGTSTP, &sa, NULL) == -1)
	{
		perror("sigaction SIGSTP");
		exit(EXIT_FAILURE);
	}

	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction SIGCONT");
		exit(EXIT_FAILURE);
	}
	
	if (isatty(STDIN_FILENO))
	{
		fprintf(stderr, "Terminal FG process group: %ld\n",
				(long) tcgetpgrp(STDIN_FILENO));
	

		fprintf(stderr, "Command	PID	PPID	PGRP	SID\n");

		cmdNum = 0;
	}

	else
	{
		if (read(STDIN_FILENO, &cmdNum, sizeof(cmdNum)) <= 0)
		{
			perror("read: got EOF or error");
			exit(EXIT_FAILURE);
		}
	}

	cmdNum++;

	fprintf(stderr, "%4d %6ld %6ld %6ld %6ld\n",
			cmdNum,
			(long) getpid(),
			(long) getppid(),
			(long) getpgrp(),
			(long) getsid(0));

	if (!isatty(STDOUT_FILENO))
	{
		if (write(STDOUT_FILENO, &cmdNum, sizeof(cmdNum)) == -1)
		{
			perror("write to pipe failed");
		}
	}

	for (;;)
	{
		pause();
	}

	return 0;
}


