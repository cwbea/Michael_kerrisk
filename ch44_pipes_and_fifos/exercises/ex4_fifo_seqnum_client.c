#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <signal.h>
#include <string.h>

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


int main(void)
{
	int serverFd, clientFd;
	struct request req;
	struct response resp;
	char clientFifo[CLIENT_FIFO_NAME_LEN];

	snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE,
			(long)getpid());

	if (mkfifo(clientFifo, S_IRUSR | S_IWUSR | S_IWGRP) == -1)
	{
		perror("mkfifo clientFifo");
		exit(EXIT_FAILURE);
	}

	//open well known server for writing
	serverFd = open(SERVER_FIFO, O_WRONLY | O_NONBLOCK);
	if (serverFd == -1)
	{
		perror("server not available");
		unlink(clientFifo);
		exit(EXIT_FAILURE);
	}

	//prepare the request
	req.pid = getpid();
	req.seqLen = 5;

	//write the request to the server FIFO
	if (write(serverFd, &req, sizeof(struct request)) != sizeof(struct request))
	{
		fprintf(stderr, "Error writing request to server\n");
		unlink(clientFifo);
		exit(EXIT_FAILURE);
	}
	
	//open client FIFO to read server's response
	clientFd = open(clientFifo, O_RDONLY);
	if (clientFd == -1)
	{
		perror("open client FIFO for reading");
		unlink(clientFifo);
		exit(EXIT_FAILURE);
	}

	//read response from the server
	if (read(clientFd, &resp, sizeof(struct response)) != sizeof(struct response))
	{
		fprintf(stderr, "Error reading response\n");
		unlink(clientFifo);
		exit(EXIT_FAILURE);
	}

	printf("Client received sequence number: %d\n", resp.seqNum);

	if (close(clientFd) == -1)
		perror("close clientFd");

	if (close(serverFd) == -1)
		perror("close serverFd");

	if (unlink(clientFifo) == -1)
		perror("unlink clientFifo");

	exit(EXIT_SUCCESS);
}



		
		

