#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/stat.h>
#include <errno.h>
#include <sys/msg.h>

#define KEY_FILE "/tmp/msgqueue.key"
#define MQ_PERMS (S_IRUSR | S_IWUSR | S_IRGRP)

int main(int argc, char *argv[])
{
	int msqid;
	key_t key;

	//generate a unique key for the message queue
	key = ftok(KEY_FILE, 1);
	if (key == -1)
	{
		perror("ftok");
		exit(EXIT_FAILURE);
	}

	//try to create a new message queue exclusively
	while ((msqid = msgget(key, IPC_CREAT | IPC_EXCL | MQ_PERMS)) == -1)
	{
		if (errno == EEXIST) //if msg queue with this key already exists
		{
			//retrieve the existing queue ID
			msqid = msgget(key, 0);
			if (msqid == -1)
			{
				perror("msgget");
				exit(EXIT_FAILURE);
			}

			//remove the old queue
			if (msgctl(msqid, IPC_RMID, NULL) == -1)
			{
				perror("msgctl");
				exit(EXIT_FAILURE);
			}

			printf("Removed old message queue (id=%d)\n", msqid);
		}
		else
		{
			//some other error, give up
			perror("msgget");
			exit(EXIT_FAILURE);
		}
	}

	printf("Message queue created successfully (id=%d)\n", msqid);

	exit(EXIT_SUCCESS);
}

