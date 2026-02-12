#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <ctype.h>

#define SERVER_FIFO "/tmp/seqnum_sv"
#define CLIENT_FIFO_TEMPLATE "/tmp/seqnum_cl.%ld"
#define CLIENT_FIFO_NAME_LEN 256

static char clientFifo[CLIENT_FIFO_NAME_LEN];


int getInt(const char *arg, const char *name)
{
	char *endptr;
	long val = strtol(arg, &endptr, 10);

	if (*endptr != '\0')
	{
		fprintf(stderr, "%s: Not a valid number\n", name);
		exit(EXIT_FAILURE);
	}

	if (val <= 0)
	{
		fprintf(stderr, "%s: Value must be > 0\n", name);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}


struct request
{
	pid_t pid;
	int seqLen;
} req;

struct response
{
	int seqNum;
} resp;


int main(int argc, char *argv[])
{
	umask(0);

	snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE, 
			(long)getpid());

	//create client FIFO
	if (mkfifo(clientFifo, S_IRUSR | S_IWUSR | S_IWGRP) == -1 && errno != EEXIST)
	{
		perror("mkfifo client");
		exit(EXIT_FAILURE);
	}

	int serverFd;

	//set up the request
	req.pid = getpid();
	req.seqLen = (argc > 1) ? getInt(argv[1], "seq-len") : 1;

	//open the server FIFO for writing
	serverFd = open(SERVER_FIFO, O_WRONLY);
	if (serverFd == -1)
	{
		perror("open SERVER_FIFO");
		exit(EXIT_FAILURE);
	}

	//write the request to the server
	if (write(serverFd, &req, sizeof(req)) != sizeof(req))
	{
		fprintf(stderr, "Can't write to server\n");
		exit(EXIT_FAILURE);
	}

	//open the client FIFO for reading
	int clientFd;
	clientFd = open(clientFifo, O_RDONLY);
	if (clientFd == -1)
	{
		perror("open client FIFO for reading");
		exit(EXIT_FAILURE);
	}

	//read the response from the server
	if (read(clientFd, &resp, sizeof(resp)) != sizeof(resp))
	{
		fprintf(stderr, "can't read response from server\n");
		exit(EXIT_FAILURE);
	}

	if (close(serverFd) == -1)
	{
		perror("close serverFd");
		exit(EXIT_FAILURE);
	}

	if (close(clientFd) == -1)
	{
		perror("close clientFd");
		exit(EXIT_FAILURE);
	}
	
	if (unlink(clientFifo) == -1)
	{
		perror("unlink clientFifo");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}


