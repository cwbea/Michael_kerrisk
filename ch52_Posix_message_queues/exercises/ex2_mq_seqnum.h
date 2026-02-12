#include <sys/types.h>
#include <mqueue.h>
#include "tlpi_hdr.h"

#define SERVER_MQUEUE "/seqnum_sv"
#define CLIENT_MQUEUE_TEMPLATE "/seqnum_cl_%ld"

struct request
{
	pid_t pid;
	int seqLen;
};

struct response
{
	int seqNum;
};

#define REQUEST_PRIO 1
#define RESPONSE_PRIO 2
