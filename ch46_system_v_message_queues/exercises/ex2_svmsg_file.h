#ifndef SVMSGS_FILE_H
#define SVMSGS_FILE_H

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/stat.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define ERR_EXIT(msg) do { perror(msg); exit(EXIT_FAILURE);} while (0)

#define SERVER_KEY 0X1aaaaaa1


//types of msgs sent from server to client
#define REQ_MTYPE 1
#define RESP_MT_DATA 2
#define RESP_MT_END 3
#define RESP_MT_FAILURE 4

#define RESP_PAYLOAD_SIZE 4096

struct requestMsg
{
	long mtype;
	int clientQueueId;
	char pathname[PATH_MAX];
};

//size of the request msg mtext portion for msgrcv/msgsnd
#define REQ_MSG_SIZE (offsetof(struct requestMsg, pathname) -  \
		     offsetof(struct requestMsg, clientQueueId) + PATH_MAX)

#define RESP_MSG_SIZE 8192

struct responseMsg
{
	long mtype;
	int seqNum;
	char data[RESP_MSG_SIZE];
};



#endif

