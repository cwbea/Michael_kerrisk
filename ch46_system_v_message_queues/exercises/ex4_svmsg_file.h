#ifndef SVMSG_FILE_H
#define SVMSG_FILE_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <stddef.h>
#include <limits.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>

static void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

static void errMsg(const char *msg)
{
	perror(msg);
}

//structure for client -> server messages
struct requestMsg
{
	long mtype;
	int clientId;
	char pathname[PATH_MAX];
};

//size of the mtext part of requestMsg
#define REQ_MSG_SIZE (offsetof(struct requestMsg, pathname) - \
		     offsetof(struct requestMsg, clientId) + PATH_MAX)

//structure for server -> client messages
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

