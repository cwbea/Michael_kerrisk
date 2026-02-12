#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define SERVER_FIFO "/tmp/seqnum_sv"
#define CLIENT_FIFO_TEMPLATE "/tmp/seqnum_cl.%ld"
#define CLIENT_FIFO_NAME_LEN 256
#define BACKUP_FILE "seqnum_backup.txt"

//client->server request
struct request
{
	pid_t pid;
	int seqLen;
};

//server->client response
struct response
{
	int seqNum;
};

int main(void)
{
	int serverFd;
	umask(0);

	//create the well known server FIFO
	if (mkfifo(SERVER_FIFO, S_IRUSR | S_IWUSR | S_IWGRP) == -1 && errno != EEXIST)
	{
		perror("mkfifo");
		exit(EXIT_FAILURE);
	}
	
	int dummyFd;  //dummy write descriptor

	//open the server FIFO for reading client requests
	serverFd = open(SERVER_FIFO, O_RDONLY);
	if (serverFd == -1)
	{
		perror("open server FIFO for reading");
		exit(EXIT_FAILURE);
	}

	//open dummy write end so read() never returns EOF
	dummyFd = open(SERVER_FIFO, O_WRONLY);
	if (dummyFd == -1)
	{
		perror("open dummyFd");
		exit(EXIT_FAILURE);
	}

	int backupFd;
	backupFd = open(BACKUP_FILE, O_RDWR | O_CREAT, 0666);
	if (backupFd == -1)
	{
		perror("open BACKUP_FILE");
		exit(EXIT_FAILURE);
	}

	//ignore SIGPIPE so the server doesn't crash if client disconnects
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
	{
		perror("signal");
		exit(EXIT_FAILURE);
	}

	//declare variables for the main request handling loop
	struct request req;
	struct response resp;
	char clientFifo[CLIENT_FIFO_NAME_LEN];
	int seqNum = 0;

	printf("Server is now waiting for client requests...\n");
	
	for (;;)
	{
		//read client's request
		ssize_t numRead = read(serverFd, &req, sizeof(struct request));
		//if read() fails or incomplete, skip this iteration
		if (numRead != sizeof(struct request))
		{
			fprintf(stderr, "Error reading request: discarding.\n");
			continue;
		}

		snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE,
				(long)req.pid);
		
		printf("Received request from client PID %ld asking for %d numbers.\n",
				(long)req.pid, req.seqLen);

		
		
		int clientFd; //file descriptor for the client FIFO

		//open the client FIFO for writing the response
		clientFd = open(clientFifo, O_WRONLY);
		if (clientFd == -1)
		{
			perror(clientFifo);
			continue;
		}

		resp.seqNum = seqNum;

		//write the response to the client FIFO
		if (write(clientFd, &resp, sizeof(struct response)) != 
				sizeof(struct response))
		{
			fprintf(stderr, "Error writing to FIFO %s\n", clientFifo);
		}

		if (close(clientFd) == -1)
			perror("close clientFd");

		//update the server's sequence number
		seqNum += req.seqLen;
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







	

