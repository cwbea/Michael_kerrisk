#include "ex4_svmsg_file.h"

static int clientId;

static int getServerQueueId(void)
{
	FILE *fp = fopen("/tmp/svmsg_server_id", "r");
	if (fp == NULL)
		errExit("fopen - could not open server ID file");

	int serverId;
	if (fscanf(fp, "%d", &serverId) != 1)
		errExit("fscanf - invalid server ID file content");
	fclose(fp);

	return serverId;
}

static void removeQueue(void)
{
	if (msgctl(clientId, IPC_RMID, NULL) == -1)
		errExit("msgctl - remove client queue");
}

static void usageErr(const char *pathname, ...)
{
	perror("pathname");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	struct requestMsg req;
	struct responseMsg resp;
	ssize_t msgLen, totBytes;
	int serverId, numMsgs;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s pathname\n", argv[0]);

	//get the server's msg queue ID dynamically
	serverId = getServerQueueId();

	//create a private queue for receiving responses
	clientId = msgget(IPC_PRIVATE, S_IRUSR | S_IWUSR | S_IWGRP);
	if (clientId == -1)
		errExit("msgget - client message queue");

	//register cleanup handler
	if (atexit(removeQueue) != 0)
		errExit("atexit");

	//prepare the request msg
	req.mtype = 1; //generic: msg type not important for client->server
	req.clientId = clientId;  //server knows where to reply
	strncpy(req.pathname, argv[1], sizeof(req.pathname) -1);
	req.pathname[sizeof(req.pathname) - 1] = '\0';

	//send the request msg to the server
	if (msgsnd(serverId, &req, REQ_MSG_SIZE, 0) == -1)
		errExit("msgsnd");

	//wait for the server's first response
	msgLen = msgrcv(clientId, &resp, RESP_MSG_SIZE, 0, 0);
	if (msgLen == -1)
		errExit("msgrcv");

	//check if the server reported a failure
	if (resp.mtype == RESP_MT_FAILURE)
	{
		printf("%s\n", resp.data);
		exit(EXIT_FAILURE);
	}

	//handle incoming file data messages
	//process msgs containing file data
	totBytes = msgLen;
	numMsgs = 1;

	while (resp.mtype == RESP_MT_DATA)
	{
		msgLen = msgrcv(clientId, &resp, RESP_MSG_SIZE, 0, 0);
		if (msgLen == -1)
			errExit("msgrcv");

		totBytes += msgLen;
		numMsgs++;
	}

	printf("Received %ld bytes (%d messages)\n", (long) totBytes, numMsgs);

	exit(EXIT_SUCCESS);
}



