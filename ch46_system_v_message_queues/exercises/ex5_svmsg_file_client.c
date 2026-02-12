#include "ex5_svmsg_file.h"


static int clientId;

void fatal(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	if (errno != 0)
	{
		fprintf(stderr, ": %s\n", strerror(errno));
	}
	else
	{
		fprintf(stderr, "\n");
	}
	exit(EXIT_FAILURE);
}

//empty SIGALRM handler to interrupt blocking syscalls
static void sigalrm_handler(int sig)
{
	(void)sig;
}

void install_sigalrm_handler(void)
{
	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = sigalrm_handler;
	//do not set SA_RESTART, otherwise blocking syscalls may be restarted
	if (sigaction(SIGALRM, &sa, NULL) == -1)
		fatal("sigaction");
}

//timed msgsnd: timeout_sec == 0 means no timeout (blocking behavior)
int msgsnd_timed
(int msqid, const void *msgp, size_t msgsz, int msgflg, unsigned int timeout_sec)
{
	if (timeout_sec > 0)
		alarm(timeout_sec);

	if (msgsnd(msqid, msgp, msgsz, msgflg) == -1)
	{
		int saved = errno;
		alarm(0); //cancel alarm
		if (saved == EINTR)
			errno = ETIMEDOUT;
		else
			errno = saved;
		return -1;
	}

	alarm(0);


	return 0;
}


ssize_t msgrcv_timed
(int msqid, void *msgp, size_t msgsz, long msgtyp, 
 int msgflg, unsigned int timeout_sec)
{
	if (timeout_sec > 0)
		alarm(timeout_sec);

	ssize_t ret = msgrcv(msqid, msgp, msgsz, msgtyp, msgflg);
	
	int saved = errno;
	alarm(0);

	if (ret == -1)
	{
		if (saved == EINTR)
			errno = ETIMEDOUT;
		else
			errno = saved;
		return -1;
	}

	return ret;
}

static void removeQueue(void)
{
	if (msgctl(clientId, IPC_RMID, NULL) == -1)
		fatal("msgctl removeQueue failed");
}

int main(int argc, char *argv[])
{
	int serverId;
	struct requestMsg req;
	struct responseMsg resp;
	unsigned int timeout_sec = 5;
	unsigned int recv_timeout_sec = 5;
	ssize_t totBytes = 0;
	int msgLen;
	int numMsgs = 1;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		fatal("Usage: %s <pathname>", argv[0]);

	//install SIGALRM handler for timeouts
	install_sigalrm_handler();

	//get the server queue identifier
	serverId = msgget(SERVER_KEY, S_IWUSR);
	if (serverId == -1)
		fatal("msgget - server queue");

	//create private message queue for receiving responses
	clientId = msgget(IPC_PRIVATE, S_IRUSR | S_IWUSR | S_IWGRP);
	if (clientId == -1)
		fatal("msgget - client queue");

	//ensure queue is deleted automatically on exit
	if (atexit(removeQueue) != 0)
		fatal("atexit registration failed");

	printf("Client queue created successfully. Ready to send request...\n");

	//copy the requested file path into req.pathname
	if (strlen(argv[1]) > sizeof(req.pathname) - 1)
		fatal("pathname too long (max %ld bytes)", 
				(long)sizeof(req.pathname) - 1);

	req.mtype = 1;
	req.clientId = clientId;
	strncpy(req.pathname, argv[1], sizeof(req.pathname) - 1);
	req.pathname[sizeof(req.pathname) - 1] = '\0';

	printf("Sending request to server...\n");

	if (msgsnd_timed(serverId, &req, REQ_MSG_SIZE, 0, timeout_sec) == -1)
	{
		if (errno == ETIMEDOUT)
			fatal("Timed out waiting to send request to server");
		else
			fatal("msgsnd_timed failed");
	}

	printf("Request sent successfully within timeout.\n");


	printf("Waiting for server response...\n");

	msgLen = msgrcv_timed(clientId, &resp, RESP_MSG_SIZE, 0, 0, 
			recv_timeout_sec);
	if (msgLen == -1)
	{
		if (errno ==ETIMEDOUT)
			fatal("TImed out waiting for server response");
		else
			fatal("msgrcv_timed failed");
	}

	//if the server reported a failure, print the msg and exit
	if (resp.mtype == RESP_MT_FAILURE)
	{
		printf("Server error: %s\n", resp.data);
		exit(EXIT_FAILURE);
	}

	printf("first response received successfully.\n");

	
	//keep receiving until the server sends a msg that is not data
	while (resp.mtype == RESP_MT_DATA)
	{
		msgLen = msgrcv_timed(clientId, &resp, RESP_MSG_SIZE, 0, 0, 
				recv_timeout_sec);
		if (msgLen == -1)
		{
			if (errno == ETIMEDOUT)
				fatal("Timed out waiting for next data message");
			else
				fatal("msgrcv_timed failed");
		}

		totBytes += msgLen;
		numMsgs++;
	}

	printf("Received %ld bytes in %d messages\n", (long)totBytes, numMsgs);

	printf("File transfer completed successfully.\n");


	exit(EXIT_SUCCESS);
}


	

	


