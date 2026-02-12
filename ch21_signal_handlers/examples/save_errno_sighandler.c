#define _XOPEN_SOURCE 600
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <string.h>

static void handler(int sig)
{
	int savedErrno = errno;

	write(STDOUT_FILENO, "Handler running\n", 16);

	errno = savedErrno;
}

int main()
{
	struct sigaction sa;
	sa.sa_handler = handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);

	if (sigaction(SIGALRM, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	FILE *fp  = fopen("nonexistent.txt", "r");
	if (fp == NULL)
	{
		perror("fopen");
	}
	
	int e = errno;
	printf("Before alarm: errno=%d (%s)\n", e, strerror(errno));

	alarm(1);

	pause();

	printf("After alarm: errno=%d (%s)\n", e, strerror(errno));

	return 0;
}

