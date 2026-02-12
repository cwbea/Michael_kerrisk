#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

struct msg_buffer
{
	long mtype;
	char mtext[100];
};

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		printf("Usage: %s <num_blocks> <block_size>\n", argv[0]);
		return 1;
	}

	int num_blocks = atoi(argv[1]);
	int block_size = atoi(argv[2]);

	key_t key;
	int msgid;
	struct msg_buffer message;
	struct timeval start, end;
	double elapsed;

	//Generate a unique key for the message queue
	key = ftok(".", 'Q');
	if (key == -1)
	{
		perror("ftok");
		exit(EXIT_FAILURE);
	}

	//create the message queue with read &write permissions
	msgid = msgget(key, IPC_CREAT | 0666);
	if (msgid == -1)
	{
		perror("msgget");
		exit(EXIT_FAILURE);
	}

	message.mtype = 1;
	memset(message.mtext, 'A', sizeof(message.mtext));

	//Record start time
	gettimeofday(&start, NULL);

	for (int i = 0; i < num_blocks; i++)
	{
		msgsnd(msgid, &message, block_size, 0);
		msgrcv(msgid, &message, block_size, 1, 0);
	}

	gettimeofday(&end, NULL);

	elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6;

	double total_bytes = (double) num_blocks * block_size;
	double bandwidth = total_bytes / elapsed;

	printf("Transferred %.0f bytes in %.6f seconds\n", total_bytes, elapsed);
	printf("Bandwidth %.2f bytes/second\n", bandwidth);

	//Remove message queue when done
	if (msgctl(msgid, IPC_RMID, NULL) == -1)
	{
		perror("msgctl");
		exit(EXIT_FAILURE);
	}

	return 0;
}




