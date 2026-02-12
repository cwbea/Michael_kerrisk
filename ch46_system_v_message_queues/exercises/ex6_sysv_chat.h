#ifndef CHAT_H
#define CHAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <signal.h>

#define TEXT_SIZE 256

//structure for each chat message
struct chatMsg
{
	long mtype;
	pid_t senderPid;
	char senderName[32];
	char text[TEXT_SIZE];
};

#endif



