#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>

#define SERVER_FIFO "/tmp/fifo_seqnum_server"
#define CLIENT_FIFO_TEMPLATE "/tmp/fifo_seqnum_client.%ld"
#define CLIENT_FIFO_NAME_LEN 256

struct request
{
	pid_t pid;
	int seqLen;
};

struct response
{
	int seqNum;
};

volatile sig_atomic_t sigCaught = 0;

//signal handler
static void removeServerFifo(int sig)
{
	(void) sig;

	sigCaught = 1;
}

int main(void)
{
	int serverFd, dummyFd, clientFd;
	char clientFifo[CLIENT_FIFO_NAME_LEN];
	struct request req;
	struct response resp;
	int seqNum = 0;

	mode_t oldMask = umask(0);

	if (mkfifo(SERVER_FIFO, S_IRUSR | S_IWUSR | S_IWGRP) == -1 && errno != EEXIST)
	{
		perror("mkfifo");
		exit(EXIT_FAILURE);
	}

	umask(oldMask);

	//open server FIFO for reading
	serverFd = open(SERVER_FIFO, O_RDONLY);
	if (serverFd == -1)
	{
		perror("open server FIFO for reading");
		exit(EXIT_FAILURE);
	}

	//open dummy write descriptor to keep FIFO open
	dummyFd = open(SERVER_FIFO, O_WRONLY);
	if (dummyFd == -1)
	{
		perror("open dummyFd");
		exit(EXIT_FAILURE);
	}

	//ignore SIGPIPE
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
	{
		perror("signal SIGPIPE");
		exit(EXIT_FAILURE);
	}

	//handle SIGINT and SIGTERM for cleanup
	if (signal(SIGINT, removeServerFifo) == SIG_ERR ||
	    signal(SIGTERM, removeServerFifo) == SIG_ERR)
	{
		perror("signal install");
		exit(EXIT_FAILURE);
	}
	
	//infinite loop to handle client requests
	for (;;)
	{
		if (sigCaught) //if signal caught, cleanup and exit
		{
			if (close(serverFd) == -1)
				perror("close serverFd");

			if (close(dummyFd) == -1)
				perror("close dummyFd");

			if (unlink(SERVER_FIFO) == -1)
				perror("unlink SERVER_FIFO");

			printf("\nServer FIFO removed. Terminating cleanly.\n");
			exit(EXIT_SUCCESS);
		}

		//read request from client
		ssize_t numRead = read(serverFd, &req, sizeof(struct request));
		if (numRead == 0) continue; //no data
		if (numRead != sizeof(struct request))
		{
			fprintf(stderr, "Error reading request; discarding\n");
			continue;
		}

		//build client FIFO name
		snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE,
				(long) req.pid);

		//open client FIFO for writing
		clientFd = open(clientFifo, O_WRONLY);
		if (clientFd == -1)
		{
			perror(clientFifo);
			continue;
		}

		//send response
		resp.seqNum = seqNum;
		if (write(clientFd, &resp, sizeof(struct response)) != 
				sizeof(struct response))
			fprintf(stderr, "Error writing to FIFO %s\n", clientFifo);

		if (close(clientFd) == -1)
			perror("close clientFd");

		seqNum += req.seqLen;
	}

	//this part executes only if the loop somehow ends
	if (close(serverFd) == -1)
		perror("close serverFd");

	if (close(dummyFd) == -1)
		perror("close dummyFd");

	if (unlink(SERVER_FIFO) == -1)
		perror("unlink SERVER_FIFO");

	exit(EXIT_SUCCESS);
}








