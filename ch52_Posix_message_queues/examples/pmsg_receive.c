#include <mqueue.h>
#include "tlpi_hdr.h"

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s [-n] name\n", progName);
	fprintf(stderr, "	-n    Use O_NONBLOCK flag\n");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	int flags = O_RDONLY;
	int opt;

	while ((opt = getopt(argc, argv, "n")) != -1)
	{
		if (opt == 'n')
		{
			flags |= O_NONBLOCK;
		}
		else
		{
			usageError(argv[0]);
		}
	}

	//if no queue name provided
	if (optind >= argc)
		usageError(argv[0]);

	//open message queue
	mqd_t mqd;
	mqd = mq_open(argv[optind], flags);
	if (mqd == (mqd_t) -1)
	{
		errExit("mq_open");
	}

	//get queue attributes
	struct mq_attr attr;

	if (mq_getattr(mqd, &attr) == -1)
		errExit("mq_getattr");

	//allocate a buffer
	void *buffer = malloc(attr.mq_msgsize);
	if (buffer == NULL)
		errExit("malloc");

	//receive the message
	unsigned int prio;
	ssize_t numRead;

	numRead = mq_receive(mqd, buffer, attr.mq_msgsize, &prio);
	if (numRead == -1)
	{
		errExit("mq_receive");
	}

	printf("Read %ld bytes, priority = %u\n", (long) numRead, prio);

	//print the message
	if (write(STDOUT_FILENO, buffer, numRead) == -1)
	{
		errExit("write");
	}

	write(STDOUT_FILENO, "\n", 1);

	exit(EXIT_SUCCESS);
}


	
