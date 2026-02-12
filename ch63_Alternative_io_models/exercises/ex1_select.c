#include <time.h>
#include <sys/select.h>
#include <sys/time.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	int numPipes, j, ready, randPipe, numWrites, nfds;
	int (*pfds)[2];
	fd_set readfds;

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s num-pipes [num-writes]\n", argv[0]);

	numPipes = getInt(argv[1], GN_GT_0, "num-pipes");

	pfds = calloc(numPipes, sizeof(int[2]));
	if (pfds == NULL)
		errExit("malloc");

	nfds = 0;

	for (j = 0; j < numPipes; j++)
	{
		//pfds[j][0] = read end
		//pfds[j][1] = write end
		if (pipe(pfds[j]) == -1)
			errExit("pipe %d", j);

		if (pfds[j][0] >= nfds)
			nfds = pfds[j][0] + 1;
	}

	numWrites = (argc > 2) ? getInt(argv[2], GN_GT_0, "num-writes") : 1;

	srandom((int)time(NULL));

	for (j = 0; j < numWrites; j++)
	{
		randPipe = random() % numPipes;

		printf("Writing to fd: %3d (read fd: %3d)\n",
			pfds[randPipe][1], pfds[randPipe][0]);

		if (write(pfds[randPipe][1], "a", 1) == -1)
			errExit("write %d", pfds[randPipe][1]);
	}

	FD_ZERO(&readfds);

	for (j = 0; j < numPipes; j++)
	{
		FD_SET(pfds[j][0], &readfds);
	}

	ready = select(nfds, &readfds, NULL, NULL, NULL);
	if (ready == -1)
		errExit("select");

	printf("select() returned: %d\n", ready);

	for (j = 0; j < numPipes; j++)
		if (FD_ISSET(pfds[j][0], &readfds))
			printf("Readable: %d %3d\n", j, pfds[j][0]);

	exit(EXIT_SUCCESS);
}






		


