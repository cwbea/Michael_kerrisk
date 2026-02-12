#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <signal.h>
#include "ex2_svmsg_file.h"


int msqid;

static void err_exit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

static void err_msg(const char *msg)
{
	fprintf(stderr, "%s: %s\n", msg, strerror(errno));
}


void removeQueue(int sig)
{
	(void) sig;

	if (msgctl(msqid, IPC_RMID, NULL) == -1)
		perror("msgctl remove");
	
	printf("\nServer queue removed. Exiting cleanly.\n");
	exit(EXIT_SUCCESS);
}


int main(void)
{
	struct requestMsg req;
	struct responseMsg resp;
	int seqNum = 0;
	struct sigaction sa;

	//create (or get) the server's single msg queue
	msqid = msgget(SERVER_KEY, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
	if (msqid == -1)
	{
		if (errno == EEXIST)
		{
			//if queue already exists, just get it's ID
			msqid = msgget(SERVER_KEY, S_IRUSR | S_IWUSR);
			if (msqid == -1)
				err_exit("msgget existing queue");
		}
		else
		{
			err_exit("msgget create");
		}
	}
	
	//ignore SIGPIPE (so we don't crash if a client disappears)
	sa.sa_handler = SIG_IGN;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGPIPE, &sa, NULL) == -1)
		err_exit("sigaction");

	printf("Server ready (msqid=%d). Waiting for requests...\n", msqid);

	//optional: register a cleanup handler for SIGINT (ctrl+c)
	if (signal(SIGINT, removeQueue) ==  SIG_ERR)
		err_exit("signal");


	//receive clients request
	for (;;)
	{
		ssize_t msgLen;

		//wait for client request (only msgs of type REQ_MTYPE)
		msgLen = msgrcv(msqid, &req, REQ_MSG_SIZE, REQ_MTYPE, 0);
		if (msgLen == -1)
		{
			if (errno == EINTR)
				continue;  //interrupted by signal, retry
		
			err_exit("msgrcv");
		}

		printf("Received request:\n");
		printf("  clientQueueId = %d\n", req.clientQueueId);
		printf("  pathname      = %s\n", req.pathname);
	
		//build a response msg for this client
		resp.mtype = RESP_MT_DATA;
		resp.seqNum = seqNum;

		//send the msg to the client's queue
		if (msgsnd(req.clientQueueId, &resp, RESP_MSG_SIZE, 0) == -1)
		{
			err_msg("msgsend to client failed");
			continue;
		}

		snprintf(resp.data, sizeof(resp.data), 
				"sequence number: %d\n", seqNum);

		printf("Sent response to clientQueueId=%d (seqNum=%d)\n", 
			req.clientQueueId, resp.seqNum);

		seqNum++;
	}
}

	

	
	
	


