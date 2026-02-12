#include <time.h>
#include <poll.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	int numPipes, j, ready, randPipe, numWrites;
	int (*pfds)[2];
	struct pollfd *pollFd;

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s num-pipes [num-writes]\n", argv[0]);

	numPipes = getInt(argv[1], GN_GT_0, "num-pipes");

	pfds = calloc(numPipes, sizeof(int [2]));
	if (pfds == NULL)
		errExit("malloc");

	pollFd = calloc(numPipes, sizeof(struct pollfd));
	if (pollFd == NULL)
		errExit("malloc");

	//loop through and create each pipe
	for (j = 0; j < numPipes; j++)	
		
		//pfds[j][0] = read end
		//pfds[j][1] = write end
		if (pipe(pfds[j]) == -1)
			errExit("pipe %d", j);
	
	numWrites = (argc > 2) ? getInt(argv[2], GN_GT_0, "num-writes") : 1;

	srandom((int)time(NULL));

	//loop to perform specified number of random writes
	for (j = 0; j < numWrites; j++)
	{
		//select a random pipe index in the range [0, numPipes - 1]
		randPipe = random() % numPipes;

		printf("Writing to fd: %3d (read fd: %3d)\n",
			pfds[randPipe][1], pfds[randPipe][0]);

		if (write(pfds[randPipe][1], "a", 1) == -1)
			errExit("write %d", pfds[randPipe][1]);
	}

	//build the fd list to be supplied to poll() 
	//this list contains the read ends of all pipes
	
	for (j = 0; j < numPipes; j++)
	{ 
		//assign the read end of the pipe to be monitored
		pollFd[j].fd = pfds[j][0];

		//request notification when data is available to read
		pollFd[j].events = POLLIN;
	}

	//blocking poll
	ready = poll(pollFd, numPipes, -1);
	if (ready == -1)
		errExit("poll");

	printf("poll() returned: %d\n", ready);

	//check which pipes have data available for reading 
	
	for (j = 0; j < numPipes; j++)
		if (pollFd[j].revents & POLLIN)
			printf("Readable: %d %3d\n", j, pollFd[j].fd);

	exit(EXIT_SUCCESS);
}




