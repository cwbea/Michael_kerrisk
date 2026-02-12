#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

void handler(int sig)
{
	printf("Handler called for signal %d\n", sig);

	for (int i = 1; i <= 5; i++)
	{
		printf("     Working....(%d/5)\n", i);
		sleep(1);

		printf("Handler END for signal %d\n", sig);
	}
}


int main()
{
	struct sigaction sa;
	sigemptyset(&sa.sa_mask);
	sa.sa_handler = handler;
	sa.sa_flags = SA_NODEFER;

	if (sigaction(SIGUSR1, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	printf("Process PID = %d\n", getpid());

	printf("Send me SIGUSR1 multiple times: kill -USR1 <pid>\n");

	while (1)
	{
		printf("Waiting for a signal ...\n");
		pause();
	}

	exit(EXIT_SUCCESS);
}




