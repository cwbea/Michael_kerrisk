#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <string.h>
#include <sys/types.h>
#include <sys/msg.h>

#define MAX_MTEXT 1024

struct msg_buf
{
	long mtype;
	char mtext[MAX_MTEXT];
};

//safe string to int safely
int getInt(const char *arg, int flags, const char *varName)
{
	(void) flags;

	char *endptr;
	long val;

	val = strtol(arg, &endptr, 10);
	if (*endptr != '\0')
	{
		fprintf(stderr, "Invalid integer for %s: %s\n", varName, arg);
		exit(EXIT_FAILURE);
	}

	return (int) val;
}

void errExit(const char *msg)
{
	fprintf(stderr, "%s: %s\n", msg, strerror(errno));
	exit(EXIT_FAILURE);
}

void usageError(const char *progName, const char *msg)
{
	if (msg != NULL)
		fprintf(stderr, "%s\n", msg);
	
	fprintf(stderr, "Usage: %s [options] sqid [max-bytes]\n", progName);
	fprintf(stderr, "Options:\n");
	fprintf(stderr, " -e Use MSG_NOERROR flag\n");
	fprintf(stderr, " -n Use IPC_NOWAIT flag\n");
	fprintf(stderr, " -t Select message of given type\n");
#ifdef MSG_EXCEPT
	fprintf(stderr, " -x Use MSG_EXCEPT flag\n");
#endif

	exit(EXIT_FAILURE);
}


int main(int argc, char *argv[])
{
	int msqid;
	int flags = 0;
	int type = 0;
	ssize_t msgLen;
	ssize_t maxBytes;
	struct msg_buf msg;
	int opt;

	//parse cmdline options
	while ((opt = getopt(argc, argv, "ent:x")) != -1)
	{
		switch (opt)
		{
			case 'e':
				flags |= MSG_NOERROR;
				break;
			case 'n':
				flags |= IPC_NOWAIT;
				break;
			case 't':
				type = atoi(optarg);
				break;
#ifdef MSG_EXCEPT
			case 'x':
				flags |= MSG_EXCEPT;
				break;
#endif
			default:
				usageError(argv[0], NULL);
		}
	}

	//validate cmdline args
	if (argc < optind + 1 || argc > optind + 2)
		usageError(argv[0], "Wrong number of arguments");

	//get msg queue ID (first non option argument)
	msqid = getInt(argv[optind], 0, "msqid");

	//optional: maximum bytes to receive (second arg)
	if (argc > optind + 1)
		maxBytes = getInt(argv[optind + 1], 0, "max-bytes");
	else
		maxBytes = MAX_MTEXT;

	//receive a msg
	msgLen = msgrcv(msqid, &msg, maxBytes, type, flags);
	if (msgLen == -1)
		errExit("msgrcv");

	printf("Received: type=%ld, length=%ld", msg.mtype, (long)msgLen);

	if (msgLen > 0)
		printf("; body=%s", msg.mtext);

	printf("\n");

	exit(EXIT_SUCCESS);
}




	



