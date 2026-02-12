#include <signal.h>
#include <mqueue.h>
#include "ex2_mq_seqnum.h"


static mqd_t serverMq;

static void removeMqueue(void)
{
	mq_close(serverMq);
	mq_unlink(SERVER_MQUEUE);
}

int main(void)
{
	struct request req;
	struct response resp;
	int seqNum = 0;
	struct mq_attr attr;
	ssize_t msgLen;

	//set message queue attributes
	attr.mq_flags = 0;
	attr.mq_maxmsg = 10;
	attr.mq_msgsize = sizeof(struct request);
	attr.mq_curmsgs = 0;

	//create/open server message queue for reading
	serverMq = mq_open(SERVER_MQUEUE, O_CREAT | O_RDONLY,
			   S_IRUSR | S_IWUSR | S_IWGRP, &attr);

	if (serverMq == (mqd_t) -1)
		errExit("mq_open");
	
	if (atexit(removeMqueue) != 0)
		errExit("atexit");
	
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
		errExit("signal");

	//main server loop
	for (;;)
	{
		//receive request message
		msgLen = mq_receive(serverMq, (char *)&req, sizeof(struct request), NULL);
		if (msgLen < 0)
			errExit("mq_receive");

		if (msgLen != sizeof(struct request))
		{
			fprintf(stderr, "Received %ld bytes; discarding\n", msgLen);
			continue;
		}

		//prepare response
		resp.seqNum = seqNum;
		seqNum += req.seqLen;

		//send response to client's message queue
		char clientMqueue[100];
		snprintf(clientMqueue, sizeof(clientMqueue), 
			CLIENT_MQUEUE_TEMPLATE, (long) req.pid);

		mqd_t clientMq = mq_open(clientMqueue, O_WRONLY);
		if (clientMq == (mqd_t) -1)
		{
			errMsg("mq_open (client queue)");
			continue;
		}

		if (mq_send(clientMq, (const char *) &resp, 
			    sizeof(struct response), RESPONSE_PRIO) == -1)
			errMsg("mq_send");

		if (mq_close(clientMq) == -1)
			errMsg("mq_close");
	}

	exit(EXIT_SUCCESS);
}



	





