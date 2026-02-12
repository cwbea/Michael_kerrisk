#include <mqueue.h>
#include "tlpi_hdr.h"

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s [-n] name msg [prio]\n", progName);
	fprintf(stderr, "  -n	   Use O_NONBLOCK flag\n");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	int flags, opt;
	mqd_t mqd;
	unsigned int prio;

	flags = O_WRONLY;

	//parse -n option: set O_NONBLOCK if present
	while ((opt = getopt(argc, argv, "n")) != -1)
	{
		switch (opt)
		{
			case 'n':
				flags |= O_NONBLOCK;
				break;
			
			default:
				usageError(argv[0]);
		}
	}
	

	if (optind + 1 >= argc)
		usageError(argv[0]);

	//open the message queue in write-only mode (maybe non-blocking)
	mqd = mq_open(argv[optind], flags);
	if (mqd == (mqd_t) -1)
		errExit("mq_open");

	
	//determine priority: optional third argument
	prio = (argc > optind + 2) ? atoi(argv[optind + 2]) : 0;

	//send the message from argv[optind + 1]
	if (mq_send(mqd, argv[optind + 1], strlen(argv[optind + 1]), prio) == -1)
		errExit("mq_send");

	exit(EXIT_SUCCESS);
}
	

