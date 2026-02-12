#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 256
#define PROJ_ID 'M'
#define KEY_PATH "/tmp"

struct mq_msg
{
	long mtype;
	char mtext[MAX_MSG_SIZE];
};

int main(int argc, char *argv[])
{
	key_t key;
	int msqid;
	struct mq_msg msg;

	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s <message>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	key = ftok(KEY_PATH, PROJ_ID);
	if (key == -1)
	{
		perror("ftok");
		exit(EXIT_FAILURE);
	}

	msqid = msgget(key, 0);
	if (msqid == -1)
	{
		perror("msgget");
		fprintf(stderr, "Is the monitor program running?\n");
		exit(EXIT_FAILURE);
	}

	msg.mtype = 1;
	strncpy(msg.mtext, argv[1], MAX_MSG_SIZE - 1);
	msg.mtext[MAX_MSG_SIZE - 1] = '\0';

	if (msgsnd(msqid, &msg, strlen(msg.mtext), 0) == -1)
	{
		perror("msgsnd");
		exit(EXIT_FAILURE);
	}

	printf("Message sent: %s\n", msg.mtext);

	return EXIT_SUCCESS;
}

