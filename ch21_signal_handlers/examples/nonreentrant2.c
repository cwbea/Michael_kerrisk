#define _XOPEN_SOURCE 600
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

static int counter = 0;

static void handler(int sig)
{
	printf("Handler start: counter=%d\n", counter);

	for (volatile int i = 0; i < 1000000000; i++)
	{
	}

	counter++;

	printf("Handler end:	counter=%d\n", counter);
}


int main()
{
	struct sigaction sa;
	sa.sa_handler = handler;
	sa.sa_flags = SA_NODEFER;
	sigemptyset(&sa.sa_mask);

	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	printf("PID=%d. Send SIGINT (Ctrl+C) several times quickly!\n", getpid());

	while (1)
	{
		pause();
	}

	return 0;
}

