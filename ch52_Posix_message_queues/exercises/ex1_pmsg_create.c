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
	struct mq_attr attr = {0}; //init msg q attr to zero
	struct mq_attr *attrp = NULL; //pointer to pass to mq_open
	mqd_t mqd;

	attr.mq_maxmsg = 50;
	attr.mq_msgsize = 2048;



	
	//parse command-line options
	while ((opt = getopt(argc, argv, "cm:s:x")) != -1)	
	{
		switch (opt)
		{
			case 'c':
				flags |= O_CREAT; //set flag to create the msg q
				break;

			case 'm':
				attr.mq_maxmsg = atoi(optarg); //set max no of msgs
				attrp = &attr; //pass attrp to mq_open
				break;

			case 's':
				attr.mq_msgsize = atoi(optarg); //set max msg size
				break;

			case 'x':
				flags |= O_EXCL; //set flag for exclusive creation
				break;

			default:
				usageError(argv[0]);
		}
	}

	if (optind >= argc)
	{
		usageError(argv[0]);  //ensure q name is provided
	}

	//Handle octal permissions argument
	if (argc <= optind + 1)
	{
		perms = S_IRUSR | S_IWUSR;
	}
	else
	{
		perms = getInt(argv[optind + 1], GN_BASE_8, "octal-perms");
	}

	//open the message queue
	mqd = mq_open(argv[optind], flags, perms, attrp);
	if (mqd == (mqd_t) -1)
	{
		errExit("mq_open");
	}

	/*close the message queue (optional cleanup)
	if (mq_close(mqd) == -1)
	{
		errExit("mq_close");
	}

	//optionally, unlink the queue (delete it from the system
	if (flags & O_CREAT)
	{
		if (mq_unlink(argv[optind]) == -1)
		{
			errExit("mq_unlink");
		}
	} */


	exit(EXIT_SUCCESS);
}


