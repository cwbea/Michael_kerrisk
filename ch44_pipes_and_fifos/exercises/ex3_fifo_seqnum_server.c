#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define SERVER_FIFO "/tmp/seqnum_server_fifo"
#define CLIENT_FIFO_TEMPLATE "/tmp/seqnum_client.%ld"
#define CLIENT_FIFO_NAME_LEN 256
#define BACKUP_FILE "/tmp/seqnum_backup.txt"

struct request
{
	pid_t pid;
	int seqLen;
};

struct response
{
	int seqNum;
};


int main()
{
	int seqNum = 0;

	//open backup file for reading
	int backupFd = open(BACKUP_FILE, O_RDONLY);
	if (backupFd == -1)
	{
		if (errno != ENOENT)
		{
			perror("open backup file");
			exit(EXIT_FAILURE);
		}

		seqNum = 0;
	}
	else
	{
		if (read(backupFd, &seqNum, sizeof(seqNum)) != sizeof(seqNum))
		{
			perror("read backup file");
			seqNum = 0;
		}

		close(backupFd);
	}

	//create the well-known server FIFO
	umask(0);
	
	if (mkfifo(SERVER_FIFO, S_IRUSR | S_IWUSR | S_IWGRP) == -1 && errno != EEXIST)
	{
		perror("mkfifo");
		exit(EXIT_FAILURE);
	}

	//open server FIFO and dummy write descriptor
	int serverFd = open(SERVER_FIFO, O_RDONLY);
	if (serverFd == -1)
	{
		perror("open server FIFO for reading");
		exit(EXIT_FAILURE);
	}

	int dummyFd = open(SERVER_FIFO, O_WRONLY);
	if (dummyFd == -1)
	{
		perror("open dummyFd");
		exit(EXIT_FAILURE);
	}

	//ignore SIGPIPE
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
	{
		perror("signal");
		exit(EXIT_FAILURE);
	}

	//handle client request and update backup file
	for (;;)
	{
		struct request req;
		struct response resp;
		char clientFifo[CLIENT_FIFO_NAME_LEN];

		//read client request
		if (read(serverFd, &req, sizeof(req)) != sizeof(req))
		{
			fprintf(stderr, "Error reading request; discarding\n");
			continue;
		}

		//construct client FIFO name
		snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE,
				(long)req.pid);

		//open client FIFO for writing
		int clientFd = open(clientFifo, O_WRONLY);
		if (clientFd == -1)
		{
			perror(clientFifo);
			continue;
		}

		//prepare response
		resp.seqNum = seqNum;

		//write response to client
		if (write(clientFd, &resp, sizeof(resp)) != sizeof(resp))
			fprintf(stderr, "Error writing to FIFO %s\n", clientFifo);

		close(clientFd);

		//update sequence number
		seqNum += req.seqLen;

		//update backup file synchronously
		int backupFd = open(BACKUP_FILE, O_WRONLY | O_CREAT | O_SYNC, 0644);
		if (backupFd != -1)
		{
			if (write(backupFd, &seqNum, sizeof(seqNum)) != sizeof(seqNum))
				perror("write backup file");
			close(backupFd);
		}
		else
		{
			perror("open backup file");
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




