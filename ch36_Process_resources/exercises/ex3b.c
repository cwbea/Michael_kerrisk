#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

void sigxcpu_handler(int sig)
{
	printf("Caught signal %d (SIGXCPU: CPU time limit exceeded)\n", sig);
	exit(EXIT_SUCCESS);
}

int main()
{
	printf("Program to test RLIMIT_CPU behavior\n");
	
	struct sigaction sa;
	sa.sa_handler = sigxcpu_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;

	if (sigaction(SIGXCPU, &sa, NULL) == -1)
	{
		perror("sigaction failed");
		exit(EXIT_FAILURE);
	}


	struct rlimit rl;
	if (getrlimit(RLIMIT_CPU, &rl) == -1)
	{
		perror("getrlimit failed");
		exit(EXIT_FAILURE);
	}

	printf("Current CPU limits -> soft: %ld sec, Hard: %ld sec\n",
			rl.rlim_cur, rl.rlim_max);

	rl.rlim_cur = 3;
	if (setrlimit(RLIMIT_CPU, &rl) == -1)
	{
		perror("setrlimit failed");
		exit(EXIT_FAILURE);
	}

	printf("New soft CPU limit set to %ld seconds\n", rl.rlim_cur);

	printf("Starting CPU-intensive task...\n");
	while (1)
	{
		volatile long x = 0;
		x++;
	}


	exit(EXIT_SUCCESS);
}
