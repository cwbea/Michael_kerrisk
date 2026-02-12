#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define SERVER_FIFO "/tmp/seqnum_server_fifo"
#define CLIENT_FIFO_TEMPLATE "/tmp/seqnum_client.%ld"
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


int main(int argc, char *argv[])
{
	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s <sequence length>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int seqLen = atoi(argv[1]);
	if (seqLen <= 0)
	{
		fprintf(stderr, "Sequence length must be positive\n");
		exit(EXIT_FAILURE);
	}

	//create the client FIFO
	char clientFifo[CLIENT_FIFO_NAME_LEN];
	snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE, 
			(long)getpid());

	if (mkfifo(clientFifo, S_IRUSR | S_IWUSR | S_IWGRP) == -1 && errno != EEXIST)
	{
		perror("mkfifo client");
		exit(EXIT_FAILURE);
	}

	//send request to server
	struct request req;
	req.pid = getpid();
	req.seqLen = seqLen;

	int serverFd = open(SERVER_FIFO, O_WRONLY);
	if (serverFd == -1)
	{
		perror("open server FIFO");
		exit(EXIT_FAILURE);
	}

	if (write(serverFd, &req, sizeof(req)) != sizeof(req))
	{
		perror("write to server FIFO");
		close(serverFd);
		exit(EXIT_FAILURE);
	}

	close(serverFd);

	//read response from server
	struct response resp;
	int clientFd = open(clientFifo, O_RDONLY);
	if (clientFd == -1)
	{
		perror("open client FIFO");
		unlink(clientFifo);
		exit(EXIT_FAILURE);
	}

	if (read(clientFd, &resp, sizeof(resp)) != sizeof(resp))
	{
		perror("read from client FIFO");
		close(clientFd);
		unlink(clientFifo);
		exit(EXIT_FAILURE);
	}

	printf("Received sequence starting at: %d\n", resp.seqNum);
	close(clientFd);

	//remove client FIFO after reading the response
	if (unlink(clientFifo) == -1)
	{
		perror("unlink client FIFO");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}



