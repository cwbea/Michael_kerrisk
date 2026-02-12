#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

static void sigabrt_handler(int sig)
{
	printf("Signal handler: caught signal %d (%s)\n", sig, strsignal(sig));
	fflush(stdout);
	_exit(EXIT_FAILURE);
}

int main(void)
{
	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = sigabrt_handler;

	if (sigaction(SIGABRT, &sa, NULL) == -1)
	{
		perror("sigaction");
		return EXIT_FAILURE;
	}

	printf("Handler for SIGABRT installed. Calling abort() now...\n");
	fflush(stdout);

	abort();

	return EXIT_SUCCESS;
}

