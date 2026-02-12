#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdarg.h>
#include "ex2_svmsg_file.h"

static int client_msqid;
//static int msqid = -1;
//static key_t server_key = SERVER_KEY;



void err_exit(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	if (errno != 0)
		fprintf(stderr, ":%s\n", strerror(errno));
	else
		fprintf(stderr, "\n");
	exit(EXIT_FAILURE);
}

int parse_positive_int(const char *s)
{
	char *end;
	long v = strtol(s, &end, 10);
	if (end == s || *end != '\0' || v <= 0 || v > INT_MAX)
		return -1;
	return (int)v;
}

static void removeClientQueue(void)
{
	if (msgctl(client_msqid, IPC_RMID, NULL) == -1)
		perror("msgctl (remove client queue)");
	else
		printf("\n[Cleanup] Removed client queue (ID=%d)\n", client_msqid);
}

static void usage(const char *progName)
{
	fprintf(stderr, "Usage: %s [seq-len]\n", progName);
	fprintf(stderr, "If no seq-len is given, defaults to 1.\n");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	struct requestMsg req;
	struct responseMsg resp;
	int seqLen;

	if (argc > 2 || (argc == 2 && strcmp(argv[1], "--help") == 0))
			usage(argv[0]);

	//Get sequence length or default
	seqLen = (argc == 2) ? parse_positive_int(argv[1]) : 1;
	if (seqLen == -1)
		err_exit("Sequence length must be positive");

	//Get the server queue ID
	int server_msqid = msgget(SERVER_KEY, 0);
	if (server_msqid == -1)
		err_exit("Server message queue not found-start the server first!");

	//create a private client queue for receiving the reply
	client_msqid = msgget(IPC_PRIVATE, S_IRUSR | S_IWUSR);
	if (client_msqid == -1)
		err_exit("msgget client");

	//register cleanup function
	if (atexit(removeClientQueue) != 0)
		err_exit("atexit)");

	//fill the request structure
	req.mtype = REQ_MTYPE;
	req.clientQueueId = client_msqid;
	snprintf(req.pathname, PATH_MAX, "%d", seqLen);

	//send the message to the server
	if (msgsnd(server_msqid, &req, REQ_MSG_SIZE, 0) == -1)
		err_exit("msgsnd");

	printf("Client sent request: seqLen=%d (queue=%d)\n", seqLen, client_msqid);


	printf("Waiting for server response...\n");

	for (;;)
	{
		if (msgrcv(client_msqid, &resp, sizeof(resp) - sizeof(long), 0, 0)
				== -1)
			err_exit("msgrcv");

		if (resp.mtype == RESP_MT_FAILURE)
		{
			fprintf(stderr, "Server reported failure\n");
			break;
		}
		else if (resp.mtype == RESP_MT_DATA)
		{
			printf("%s", resp.data);
		}
		else if (resp.mtype == RESP_MT_END)
		{
			printf("\nEnd of response.\n");
			break;
		}
	}

	exit(EXIT_SUCCESS);
}



