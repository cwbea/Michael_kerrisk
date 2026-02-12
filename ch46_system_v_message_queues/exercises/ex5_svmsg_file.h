#ifndef SVMSG_FILE_H
#define SVMSG_FILE_H

#include <sys/types.h>
#include <sys/msg.h>
#include <fcntl.h>
#include <stddef.h>
#include <limits.h>    //#define PATH_MAX
#include <signal.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <stdarg.h>
#include <time.h>
#include <sys/ipc.h>


//compute offsetof safely if not defined
#ifndef offsetof
#define offsetof(TYPE, MEMBER) ((size_t) &((TYPE *)0)->MEMBER)
#endif

//message queue key for server (can be changed)
#define SERVER_KEY 0x1AAAAAA1


struct requestMsg
{
	long mtype;
	int clientId;
	char pathname[PATH_MAX];
};

#define REQ_MSG_SIZE (offsetof(struct requestMsg, pathname) - \
		       offsetof(struct requestMsg, clientId) + PATH_MAX)


#define RESP_MSG_SIZE 8192
struct responseMsg
{
	long mtype;
	char data[RESP_MSG_SIZE];
};

#define RESP_MT_FAILURE 1
#define RESP_MT_DATA 2
#define RESP_MT_END 3

#endif

