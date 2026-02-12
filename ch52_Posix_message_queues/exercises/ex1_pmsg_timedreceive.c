#include <mqueue.h>
#include <time.h>
#include "tlpi_hdr.h"

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s [-n] [-t timout] name\n", progName);
	fprintf(stderr, "  -n	Use O_NONBLOCK flag\n");
	fprintf(stderr, "  -t	Set timeout in seconds\n");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	int timeout = -1;  //default: no timeout
	int flags = O_RDONLY;
	int opt;

	//parse timeout from cmdline
	while ((opt = getopt(argc, argv, "nt:")) != -1)
	{
		switch (opt)
		{
			case 'n':
				flags |= O_NONBLOCK;
				break;

			case 't':
				timeout = atoi(optarg);
				break;

			default:
				usageError(argv[0]);
		}
	}

	//calculate the absolute timeout time
	struct timespec timeoutSpec;
	if (timeout != -1)
	{
		//get current time
		if (clock_gettime(CLOCK_REALTIME, &timeoutSpec) == -1)
			errExit("clock_gettime");

		//add the timeout (in secs) to the current time
		timeoutSpec.tv_sec += timeout;
		timeoutSpec.tv_nsec = 0;
	}
	else
	{
		timeoutSpec.tv_sec = 0;
		timeoutSpec.tv_nsec = 0; //infinite timeout for mq_timedreceive
	}
	
	//open msg queue
	mqd_t mqd = mq_open(argv[optind], flags);
	if (mqd == (mqd_t) -1)
		errExit("mq_open");

	//get queue attributes
	struct mq_attr attr;
	if (mq_getattr(mqd, &attr) == -1)
		errExit("mq_getattr");

	//allocate a buffer for the message
	void *buffer = malloc(attr.mq_msgsize);
	if (buffer == NULL)
		errExit("malloc");

	//receive the msg with timeout
	unsigned int prio;
	ssize_t numRead;

	numRead = mq_timedreceive(mqd, buffer, attr.mq_msgsize, &prio, &timeoutSpec);
	if (numRead == -1)
	{
		if (errno == ETIMEDOUT)
			fprintf(stderr, "Timeout reached while waiting for message\n");
		else
			errExit("mq_timedreceive");
	}
	else
	{
		printf("Read %ld bytes, priority = %u\n", (long) numRead, prio);
		if (write(STDOUT_FILENO, buffer, numRead) == -1)
			errExit("write");
	}

	free(buffer);

	if (mq_close(mqd) == -1)
		errExit("mq_close");

	exit(EXIT_SUCCESS);
}





