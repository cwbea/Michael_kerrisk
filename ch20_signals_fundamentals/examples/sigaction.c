#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig)
{
	printf("Handler started for signal %d\n", sig);

	for (int i = 1; i <= 5; i++)
	{
		printf("   Handler working....(%d/5)\n", i);
		sleep(1);
	}

	printf("Handler finished for signal %d\n", sig);
}

int main()
{
	struct sigaction sa;

	sigemptyset(&sa.sa_mask);

	sigaddset(&sa.sa_mask, SIGUSR2);

	sa.sa_handler = handler;

	sa.sa_flags = SA_RESTART;

	if (sigaction(SIGUSR1, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	if (sigaction(SIGUSR2, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}
	
	printf("Process PID = %d\n", getpid());
	printf("Send me SIGUSR1 and SIGUSR2 using: kill -USR1 <pid> or kill -USR2 <pid>\n");

	while (1)
	{
		printf("Waiting for a signal ...\n");

		pause();
	}

	exit(EXIT_SUCCESS);
}

