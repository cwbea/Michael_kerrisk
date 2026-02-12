#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "fifo_seqnum.h"

int main(void)
{
	int serverFd, dummyFd, clientFd;
	char clientFifo[CLIENT_FIFO_NAME_LEN];
	struct request req;
	struct response resp;
	int seqNum = 0;

	//create the well known server's FIFO
	umask(0);

	if (mkfifo(SERVER_FIFO, S_IRUSR | S_IWUSR | S_IWGRP) == -1 && errno != EEXIST)
	{
		perror("mkfifo");
		exit(EXIT_FAILURE);
	}

	//open the server for reading
	serverFd = open(SERVER_FIFO, O_RDONLY);
	if (serverFd == -1)
	{
		perror("open server FIFO for reading");
		exit(EXIT_FAILURE);
	}

	//open an extra write descriptor so read() never returns EOF
	dummyFd = open(SERVER_FIFO, O_WRONLY);
	if (dummyFd == -1)
	{
		perror("open dummyFd");
		exit(EXIT_FAILURE);
	}

	//ignore SIGPIPE so the server doesn't terminate if a client disconnects
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
	{
		perror("signal");
		exit(EXIT_FAILURE);
	}

	//infinite loop to serve client's request
	for (;;) 
	{
		//read a client request
		if (read(serverFd, &req, sizeof(struct request)) != 
				sizeof(struct request))
		{
			fprintf(stderr, "Error reading requesting; discarding\n");
			continue;
		}

		//construct client FIFO name
		snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE,
				(long) req.pid);

		//open client for writing
		clientFd = open(clientFifo, O_WRONLY);
		if (clientFd == -1)
		{
			perror(clientFifo);
			continue;
		}

		//prepare and send the response
		resp.seqNum = seqNum;
		if (write(clientFd, &resp, sizeof(struct response)) !=
				sizeof(struct response))
		{
			fprintf(stderr, "Error writing to FIFO %s\n", clientFifo);

			if (close(clientFd) == -1)
				perror("close clientFd");

			//update the server's sequence number
			seqNum += req.seqLen;
		}

	}

	//this part may never execute
	if (close(serverFd) == -1)
		perror("close serverFd");

	if (close(dummyFd) == -1)
		perror("close dummyFd");

	if (unlink(SERVER_FIFO) == -1)
		perror("unlink SERVER_FIFO");

	exit(EXIT_SUCCESS);
}

	

