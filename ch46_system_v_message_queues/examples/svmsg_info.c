#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/msg.h>

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}


int main(void)
{
	struct msginfo info;

	//ask kernel for message queue limits
	//s is for maximum ID index
	int s = msgctl(0, MSG_INFO, (struct msqid_ds *) &info);
	if (s == -1)
		errExit("msgctl");

	printf("Maximum ID index = %d\n", s);
	printf("queues in_use =    %ld\n", (long) info.msgpool);
	printf("msg_hdrs      =    %ld\n", (long) info.msgmap);
	printf("msg_bytes     =    %ld\n", (long) info.msgmax);

	return EXIT_SUCCESS;
}
