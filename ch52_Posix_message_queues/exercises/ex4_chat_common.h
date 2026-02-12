#ifndef EX4_CHAT_COMMON_H
#define EX4_CHAT_COMMON_H

#include <mqueue.h>
#include <sys/types.h>


#define MAX_MSG_SIZE 256
#define MAX_QUEUE_SIZE 10
#define QUEUE_PREFIX "/chat_" //each user has their own queue

//msg structure sent between users
typedef struct
{
	pid_t sender_pid;
	char sender_name[32];
	char message_text[MAX_MSG_SIZE];
} chat_message_t;

#endif
