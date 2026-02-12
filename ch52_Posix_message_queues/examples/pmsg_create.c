#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include "tlpi_hdr.h"

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s [-cx] [-m maxmsg] [-s msgsize] mq-name [octal-perms]\n",
			progName);

	fprintf(stderr, "-c	Create queue (O_CREAT)\n");
	fprintf(stderr, "-m	maxmsg Set maximum # of messages\n");
	fprintf(stderr, "-s	msgsize Set maximum message size\n");
	fprintf(stderr, "-x	Create exclusively (O_EXCL)\n");
	exit(EXIT_FAILURE);
}


int main(int argc, char *argv[])
{
	int flags = O_RDWR;
	int opt;
	mode_t perms;
	struct mq_attr attr = {0};  //init attributes to zero
	struct mq_attr *attrp = NULL; //pointer to pass to mq_open()
	mqd_t mqd;

	attr.mq_maxmsg = 50;
	attr.mq_msgsize = 2048;

	//parse command-line options
	while ((opt = getopt(argc, argv, "cm:s:x")) != -1)
	{
		switch (opt)
		{
			case 'c':
				flags |= O_CREAT;
				break;
			
			case 'm':
				attr.mq_maxmsg = atoi(optarg);
				attrp = &attr; //point to attr for mq_open
				break;

			case 's':
				attr.mq_msgsize = atoi(optarg);
				break;

			case 'x':
				flags |= O_EXCL;
				break;

			default:
				usageError(argv[0]);
		}
	}

	if (optind >= argc)
	{
		usageError(argv[0]);
	}

	perms = (argc <= optind + 1) ? (S_IRUSR | S_IWUSR) : 
		  getInt(argv[optind + 1], GN_BASE_8, "octal-perms");

	//open the message queue
	mqd = mq_open(argv[optind], flags, perms, attrp);
	if (mqd == (mqd_t) -1)
	{
		errExit("mq_open");
	}

	exit(EXIT_SUCCESS);
}




