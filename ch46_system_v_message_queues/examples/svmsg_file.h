#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <limits.h>
#include <stddef.h>

//key or server's message queue
#define SERVER_KEY 0x1aaaaaa1

//structure for client requests
struct requestMsg
{
	long mtype;
	int clientId;
	char pathname[PATH_MAX];
};

#define REQ_MSG_SIZE (offsetof(struct requestMsg, pathname) - \
		     offsetof(struct requestMsg, clientId) + PATH_MAX)


//structure for server responses
#define RESP_MSG_SIZE 8192

struct responseMsg
{
	long mtype;
	char data[RESP_MSG_SIZE];
};

//response message types
#define RESP_MT_FAILURE 1
#define RESP_MT_DATA 2
#define RESP_MT_END 3



