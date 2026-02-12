#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include  <unistd.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[])
{
	int numSigs;
	int sig;
	int j;
	pid_t pid;

	if (argc < 4 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s pid num-sigs sig-num [sig-num-2]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	pid = (pid_t) strtol(argv[1], NULL, 10);

	numSigs = (int) strtol(argv[2], NULL, 10);

	sig = (int) strtol(argv[3], NULL, 10);

	printf("%s: sending signal %d to process %ld, %d times\n", 
			argv[0], sig, (long) pid, numSigs);

	//send the first signal multiple times
	
	for (j = 0; j < numSigs; j++)
	{
		if (kill(pid, sig) == -1)
		{
			perror("kill");
			exit(EXIT_FAILURE);
		}
	}

	if (argc > 4)
	{
		int sig2 = (int) strtol(argv[4], NULL, 10);
		if (kill(pid, sig2) == -1)
		{
			perror("kill");
			exit(EXIT_FAILURE);
		}
	}

	printf("%s: exiting\n", argv[0]);
	exit(EXIT_SUCCESS);
}


