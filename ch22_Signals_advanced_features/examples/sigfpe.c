#include <stdio.h>
#include <signal.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

void sigfpeHandler(int sig)
{
	(void) sig;

	const char msg[] = "Caught SIGFPE (Floating Point Exception)\n";

	write(STDOUT_FILENO, msg, sizeof(msg) - 1);

	//_exit(EXIT_SUCCESS);
}

int main(int argc, char *argv[])
{
	if (argc > 1 && strchr(argv[1], 'i') != NULL)
	{
		printf("Ignoring SIGFPE\n");

		if (signal(SIGFPE, SIG_IGN) == SIG_ERR)
		{
			perror("signal");
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		printf("Catching SIGFPE\n");

		struct sigaction sa;
		sigemptyset(&sa.sa_mask);
		sa.sa_flags = SA_RESTART;
		sa.sa_handler = sigfpeHandler;

		if (sigaction(SIGFPE, &sa, NULL) == -1)
		{
			perror("sigaction");
			exit(EXIT_FAILURE);
		}
	}


	bool blockSigfpe = (argc > 1 && strchr(argv[1], 'b') != NULL);

	sigset_t previousMask;

	if (blockSigfpe)
	{
		printf("Blocking SIGFPE\n");

		sigset_t blockSet;
		sigemptyset(&blockSet);
		sigaddset(&blockSet, SIGFPE);

		if (sigprocmask(SIG_BLOCK, &blockSet, &previousMask) == -1)
		{
			perror("sigprocmask");
			exit(EXIT_FAILURE);
		}
	}

	printf("About to generate SIGFPE (division by zero)\n");

	int numerator, denominator;

	denominator = 0;
	numerator = 1 / denominator;

	denominator = numerator;


	if (blockSigfpe)
	{
		printf("Sleeping before unblocking SIGFPE\n");
		sleep(2);

		printf("Unblocking SIGFPE\n");

		if (sigprocmask(SIG_SETMASK, &previousMask, NULL) == -1)
		{
			perror("sigprocmask");
			exit(EXIT_FAILURE);
		}
	}

	printf("Shouldn't get here!\n");
	exit(EXIT_FAILURE);
}
	

		
	
	

