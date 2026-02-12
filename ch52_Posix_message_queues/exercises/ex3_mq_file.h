#ifndef EX3_MQ_FILE_H
#define EX3_MQ_FILE_H

#include <sys/types.h>
#include <mqueue.h>
#include <sys/stat.h>
#include <stddef.h>
#include <limits.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include "tlpi_hdr.h"

#define SERVER_QUEUE_NAME "/server_queue"
#define CLIENT_QUEUE_NAME_TEMPLATE "/client_%ld"
#define CLIENT_QUEUE_NAME_SIZE 32

/* Client to server */
struct requestMsg {
    pid_t clientPid;
    char pathname[PATH_MAX];
};

/* Server to client */
struct typedResponse {
    int mtype;
    char data[4096]; 
};

/* Response message types */
#define RESP_MT_FAILURE 1  /* File couldn't be opened */
#define RESP_MT_DATA 2     /* Message contains file data */
#define RESP_MT_END 3      /* File data complete */

/* Calculate message sizes */
#define REQUEST_MSG_SIZE sizeof(struct requestMsg)
#define RESPONSE_MSG_SIZE sizeof(struct typedResponse)
#define MAX_MSG_SIZE \
    (RESPONSE_MSG_SIZE > REQUEST_MSG_SIZE ?  \
     RESPONSE_MSG_SIZE : REQUEST_MSG_SIZE)

#endif /* EX3_MQ_FILE_H */
