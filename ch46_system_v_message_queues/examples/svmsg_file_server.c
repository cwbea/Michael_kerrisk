#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include "svmsg_file.h"

#define SERVER_KEY 0x1aaaaaa1

//SIGCHLD handler
static void grimReaper(int sig)
{
	(void) sig;

	//save errno as waitpid might change it
	int savedErrno = errno;
	
	//reap all terminated children without blocking
	while (waitpid(-1, NULL, WNOHANG) > 0)
		; //empty loop

	//restore errno
	errno = savedErrno;
}

//implement serveRequest() to handle a single client
static void serveRequest(const struct requestMsg *req)
{
	int fd;
	ssize_t numRead;
	struct responseMsg resp;

	//open the requested file in read-only mode
	fd = open(req->pathname, O_RDONLY);
	if (fd == -1)
	{
		//could not open file: send failure message
		resp.mtype = RESP_MT_FAILURE;
		snprintf(resp.data, sizeof(resp.data), "Couldn't open file");
		msgsnd(req->clientId, &resp, strlen(resp.data) + 1, 0);
		exit(EXIT_FAILURE);
	}

	//read file and send contents in messages of type RESP_MT_DATA
	resp.mtype = RESP_MT_DATA;
	while ((numRead = read(fd, resp.data, RESP_MSG_SIZE)) > 0)
	{
		if (msgsnd(req->clientId, &resp, numRead, 0) == -1)
			break;
	}

	//send a zero length message of type RESP_MT_END to indicate EOF
	resp.mtype = RESP_MT_END;
	msgsnd(req->clientId, &resp, 0, 0);

	close(fd);
}


int main()
{
	int serverId;
	struct sigaction sa;

	//create server message queue
	serverId = msgget(SERVER_KEY, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR | 
			              S_IWGRP);
	if (serverId == -1)
	{
		perror("msgget failed");
		exit(EXIT_FAILURE);
	}

	printf("Server message queue created. ID: %d\n", serverId);

	//set up SIGCHLD handler
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = grimReaper;
	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction failed");
		exit(EXIT_FAILURE);
	}

	struct requestMsg req;
	ssize_t msgLen;
	pid_t pid;

	//infinite loop to handle client requests
	for (;;)
	{
		//receive a client request
		msgLen = msgrcv(serverId, &req, REQ_MSG_SIZE, 0, 0);
		if (msgLen == -1)
		{
			if (errno == EINTR) //interrupted by SIGCHLD
				continue;   //restart msgrcv
			perror("msgrcv failed");
			break;              //exit loop on other errors
		}

		//fork a child to handle the request
		pid = fork();
		if (pid == -1)
		{
			perror("fork failed");
			break;
		}

		if (pid == 0)
		{
			serveRequest(&req);
			_exit(EXIT_SUCCESS);
		}
	}
	
	//clean up: remove server msg queue
	if (msgctl(serverId, IPC_RMID, NULL) == -1)
	{
		perror("msgctl failed");
		exit(EXIT_FAILURE);
	}

	printf("Server message queue removed. Exiting.\n");
	exit(EXIT_SUCCESS);
}




			              
