#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

void sigHandler(int signalNumber)
{
	static int count = 0;

	if (signalNumber == SIGINT)
	{
		count++;
		printf("Caught SIGINT (%d)\n", count);
		return;
	}

	printf("Caught SIGQUIT - that's all folks!\n");

	exit(EXIT_SUCCESS);
}

int main(void)
{
	if (signal(SIGINT, sigHandler) == SIG_ERR)
	{
		perror("signal");
		return 1;
	}

	if (signal(SIGQUIT, sigHandler) ==  SIG_ERR)
	{
		perror("signal");
		return 1;
	}

	for (;;)
	{
		pause();
	}

	return 0;
}
