#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "fifo_seqnum.h"

#define GN_GT_0 1

static char clientFifo[CLIENT_FIFO_NAME_LEN];

static void removeFifo(void)
{
	unlink(clientFifo);
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void fatal(const char *msg)
{
	fprintf(stderr, "%s\n", msg);
	exit(EXIT_FAILURE);
}

int getInt(const char *arg, int flags, const char *name)
{
	char *endptr;
	long val = strtol(arg, &endptr, 10);

	if (*endptr != '\0')
	{
		fprintf(stderr, "%s: Not a valid number\n", name);
		exit(EXIT_FAILURE);
	}

	if ((flags & GN_GT_0) && val <= 0)
	{
		fprintf(stderr, "%s: Value must be > 0\n", name);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}

int main(int argc, char *argv[])
{
	umask(0);

	//Build the client FIFO name using the process ID
	snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE, 
			(long) getpid());

	
	//create the FIFO
	if (mkfifo(clientFifo, S_IRUSR | S_IWUSR | S_IWGRP) == -1 && errno != EEXIST)
	{
		errExit("mkfifo");

		//register cleanup function to remove FIFO on exit
		if (atexit(removeFifo) != 0)
			errExit("atexit");
	}

	//construct the request
	struct request req;
	int serverFd;

	req.pid = getpid();

	req.seqLen = (argc > 1) ? getInt(argv[1], GN_GT_0, "seq-len") : 1;

	//open server FIFO for writing
	serverFd = open(SERVER_FIFO, O_WRONLY);
	if (serverFd == -1)
		errExit("open SERVER_FIFO");

	//write request to server
	if (write(serverFd, &req, sizeof(struct request)) != sizeof(struct request))
		fatal("Can't write to server");

	
	//open client FIFO and read the server's response
	struct response resp;
	int clientFd;

	//open client FIFO for reading the server's reponse
	clientFd = open(clientFifo, O_RDONLY);
	if (clientFd == -1)
		errExit("open client Fifo");

	//read the response from the server
	if (read(clientFd, &resp, sizeof(struct response)) != sizeof(struct response))
		fatal("Can't read response from server");

	printf("%d\n", resp.seqNum);

	close(serverFd);

	close(clientFd);

	exit(EXIT_SUCCESS);
}



		


