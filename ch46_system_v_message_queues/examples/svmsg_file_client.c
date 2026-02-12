#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/msg.h>
#include <unistd.h>
#include <errno.h>
#include <stdarg.h>
#include <sys/stat.h>
#include "svmsg_file.h"


static int clientId;

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void cmdLineErr(const char *msg, ...)
{
	va_list arg;
	va_start(arg, msg);
	vfprintf(stderr, msg, arg);
	va_end(arg);
	exit(EXIT_FAILURE);
}

void usageErr(const char *msg, ...)
{
	va_list arg;
	va_start(arg, msg);
	vfprintf(stderr, msg, arg);
	va_end(arg);
	exit(EXIT_FAILURE);
}

static void removeQueue(void)
{
	if (msgctl(clientId, IPC_RMID, NULL) == -1)
		errExit("msgctl");
}


int main(int argc, char *argv[])
{
	struct requestMsg req;
	struct responseMsg resp;
	int serverId;
	int numMsgs;
	ssize_t msgLen, totBytes;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("Usage: %s pathname\n", argv[0]);

	//ensure pathname fits in request message
	if (strlen(argv[1]) > sizeof(req.pathname) - 1)
			cmdLineErr("pathname too long (max: %ld bytes)\n",
				    (long) sizeof(req.pathname) - 1);


	//Get server's message queue ID
	serverId = msgget(SERVER_KEY, S_IWUSR);
	if (serverId == -1)
		errExit("msgget - server message queue");

	//create a private message queue for client
	clientId = msgget(IPC_PRIVATE, S_IRUSR | S_IWUSR | S_IWGRP);
	if (clientId == -1)
		errExit("msgget - client message queue");

	//ensure client queue is removed at program exit
	if (atexit(removeQueue) != 0)
		errExit("atexit");

	//fill in request message
	req.mtype = 1;
	req.clientId = clientId;
	strncpy(req.pathname, argv[1], sizeof(req.pathname) -1);
	req.pathname[sizeof(req.pathname) - 1] = '\0';

	//send request to server
	if (msgsnd(serverId, &req, REQ_MSG_SIZE, 0) == -1)
		errExit("msgsnd");

	//receive first response (may indicate failure)
	msgLen = msgrcv(clientId, &resp, RESP_MSG_SIZE, 0, 0);
	if (msgLen == -1)
		errExit("msgrcv");

	//check if server reported failure
	if (resp.mtype == RESP_MT_FAILURE)
	{
		printf("%s\n", resp.data);
		if (msgctl(clientId, IPC_RMID, NULL) == -1) //cleanup client queue
			errExit("msgctl");
		exit(EXIT_FAILURE);
	}
	
	//server opened file successfully; process data
	totBytes = msgLen;  //count first msg
	for (numMsgs = 1; resp.mtype == RESP_MT_DATA; numMsgs++)
	{
		msgLen = msgrcv(clientId, &resp, RESP_MSG_SIZE, 0, 0);
		if (msgLen == -1)
			errExit("msgrcv");
		totBytes += msgLen;
	}

	printf("Received %ld bytes (%d messages)\n", (long) totBytes, numMsgs);

	exit(EXIT_SUCCESS);
}




