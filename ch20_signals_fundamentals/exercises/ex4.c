#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

void handler(int sig)
{
	printf("Handler called for signal %d\n", sig);
}

int main()
{
	struct sigaction sa;
	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	
	//to simulare siginterrupt()
	sa.sa_flags = SA_RESTART;

	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	printf("Process PID = %d\n", getpid());
	printf("Try pressing Ctrl+C while I sleep...\n");

	int res = sleep(10);
	if (res > 0)
	{
		printf("Sleep was interrupted, %d seconds left\n", res);
	}
	else
	{
		printf("Sleep finished normally\n");
	}

	return 0;
}
