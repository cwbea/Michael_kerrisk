#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

static int sigint_count = 0;

void handle_sigint(int sig)
{
	printf("\nReceived signal %d (SIGINT)\n", sig);

	sigint_count++;

	if (sigint_count >= 2)
	{
		printf("Exiting program after receiving SIGINT twice.\n");
		exit(EXIT_SUCCESS);
	}
	else
	{
		printf("Press Ctrl+C to exit.\n");
	}
}

int main(void)
{
	if (signal(SIGINT, handle_sigint) == SIG_ERR)
	{
		perror("signal");
		exit(EXIT_FAILURE);
	}

	printf("Program is running. Press Ctrl+C to test signal handling.\n");

	while (1)
	{
		pause();
	}

	return 0;
}
