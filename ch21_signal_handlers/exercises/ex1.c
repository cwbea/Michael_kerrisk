#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

static void sigabort_handler(int sig)
{
	const char msg[] = "\nSignal handler: Caught SIGABRT\n";
	write(STDOUT_FILENO, msg, sizeof(msg) - 1);
	_exit(EXIT_FAILURE);
}

int main()
{
	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = sigabort_handler;

	if (sigaction(SIGABRT, &sa, NULL) == -1)
	{
		perror("sigaction");
		return EXIT_FAILURE;
	}

	write(STDOUT_FILENO, "Handler for sigabort installed now!" 
			"Calling abort()...\n", 50);

	abort();

	exit(EXIT_SUCCESS);
}
