#include <sys/types.h>
#include <sys/ipc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/msg.h>

#define MAX_MTEXT 1024

struct mbuf
{
	long mtype;
	char mtext[MAX_MTEXT];
};

int getInt(const char *str, const char *name)
{
	char *endptr;
	long val = strtol(str, &endptr, 10);
	if (*endptr != '\0')
	{
		fprintf(stderr, "Invalid %s: %s\n", name, str);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}


int main(int argc, char *argv[])
{
	int msqid, flags = 0, msgLen, opt;
	struct mbuf msg;

	//parse -n option for IPC_NOWAIT
	while ((opt = getopt(argc, argv, "n")) != -1)
	{
		if (opt == 'n')
			flags |= IPC_NOWAIT;
		else
		{
			fprintf(stderr, "Usage: %s [-n] msqid msg-type [msg-text]\n",
					argv[0]);
			exit(EXIT_FAILURE);
		}
	}

	//check number of arguments 
	if (argc < optind + 2 || argc > optind + 3)
	{
		fprintf(stderr, "Wrong number of arguments\n");
		fprintf(stderr, "Usage: %s [-n] msqid msg-type [msg-text]\n",
				argv[0]);
		exit(EXIT_FAILURE);
	}

	//convert msqid and message type from strings to int
	msqid = getInt(argv[optind], "msqid");
	msg.mtype = getInt(argv[optind + 1], "msg-type");

	//if message text is supplied
	if (argc > optind + 2)
	{
		msgLen = strlen(argv[optind + 2]) + 1; //include null terminator
		if (msgLen > MAX_MTEXT)
		{
			fprintf(stderr, "msg-text too long (max %d characters)\n",
					MAX_MTEXT);
			exit(EXIT_FAILURE);
		}

		memcpy(msg.mtext, argv[optind + 2], msgLen);
	}
	else
	{
		msgLen = 0;
	}

	//send the message to the message queue
	if (msgsnd(msqid, &msg, msgLen, flags) == -1)
	{
		perror("msgsnd failed");
		exit(EXIT_FAILURE);
	}

	printf("message sent successfully.\n");
	exit(EXIT_SUCCESS);
}

	



