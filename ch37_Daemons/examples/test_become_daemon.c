#include <stdio.h>
#include <stdlib.h>
#include "become_daemon.h"

int main(int argc, char *argv[])
{
	if (becomeDaemon(0) == -1)
	{
		perror("becomeDaemon");
		exit(EXIT_FAILURE);
	}

	unsigned int sleepTime = 20;

	if (argc > 1)
	{
		sleepTime = (unsigned int)atoi(argv[1]);
	}

	sleep(sleepTime);

	exit(EXIT_SUCCESS);
}
