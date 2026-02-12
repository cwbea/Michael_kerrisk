#include <mqueue.h>
#include "ex2_mq_seqnum.h"


static char clientMqueue[100];
static mqd_t clientMq;

static void removeClientMqueue(void)
{
	mq_close(clientMq);
	mq_unlink(clientMqueue);
}

int main(int argc, char *argv[])
{
	struct request req;
	struct response resp;
	mqd_t serverMq;
	struct mq_attr attr;
	ssize_t msgLen;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
		usageErr("%s [seq-len...]\n", argv[0]);

	//create client's unique message queue
	snprintf(clientMqueue, sizeof(clientMqueue), CLIENT_MQUEUE_TEMPLATE, (long) getpid());

	//set attributes for client's response queue
	attr.mq_flags = 0;
	attr.mq_maxmsg = 10;
	attr.mq_msgsize = sizeof(struct response);
	attr.mq_curmsgs = 0;

	clientMq = mq_open(clientMqueue, O_CREAT | O_RDONLY, S_IRUSR | S_IWUSR, &attr);
	if (clientMq == (mqd_t) -1)
		errExit("mq_open (client)");

	if (atexit(removeClientMqueue) != 0)
		errExit("atexit");

	//prepare request message
	req.pid = getpid();
	req.seqLen = (argc > 1) ? mq_getInt(argv[1], GN_GT_0, "seq-len") : 1;
	
	//open server's message queue for writing
	serverMq = mq_open(SERVER_MQUEUE, O_WRONLY);
	if (serverMq == (mqd_t) -1)
		errExit("mq_open (server)");

	//send request to server with priority
	if (mq_send(serverMq, (const char *) &req, sizeof(struct request), REQUEST_PRIO) == -1)
		fatal("mq_send to server failed");

	if (mq_close(serverMq) == -1)
		errMsg("mq_close (server)");

	//wait for response from server
	msgLen = mq_receive(clientMq, (char *) &resp, sizeof(struct response), NULL);
	if (msgLen < 0)
		fatal("mq_receive");

	if (msgLen != sizeof(struct response))
		fatal("Received %ld bytes; expected %zu\n", msgLen, sizeof(struct response));

	//display sequence number and exit
	printf("%d\n", resp.seqNum);

	exit(EXIT_SUCCESS);
}

	


	

