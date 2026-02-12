#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

#define SEQ_MULTIPLIER 32768

int main()
{
	//generate a key for the IPC object
	key_t key = ftok("/tmp", 'A');
	if (key == -1)
	{
		perror("ftok failed");
		exit(EXIT_FAILURE);
	}

	printf("Generated key: 0x%x\n", key);

	//create a msg queue
	int msqid = msgget(key, IPC_CREAT | IPC_EXCL | 0666);
	if (msqid == -1)
	{
		if (errno == EEXIST)
		{
			printf("Message queue already exists (expected with IPC_EXCL) "
					"\n");
		}
		else
		{
			perror("msgget failed");
		}
	}
	else
	{
		printf("Created new message queue, ID = %d\n", msqid);
	}

	//access an existing msg queue, 
	int existing_id = msgget(key, 0666);
	if (existing_id == -1)
	{
		perror("msgget access failed");
	}
	else
	{
		printf("Accessed existing message queue, ID = %d\n", existing_id);
	}

	//simulate kernel's sequence number(__seq) to see
	//how the IPC identifier is calculated
	//each new IPC object increments the seq value
	//note new_msqid, existing_id and msqid refer to same msg q
	//seq - 1 shows seq num actually used to calc this ipc identifier
	static int seq = 0;
	int new_msqid = msgget(key, IPC_CREAT | 0666);
	if (new_msqid == -1)
	{
		perror("msgget create failed");
		exit(EXIT_FAILURE);
	}


	int ipc_identifier = (0) + seq * SEQ_MULTIPLIER; //index 0 for simplicity
	seq++;
	printf("Simulated IPC identifier: %d (seq = %d)\n", ipc_identifier, seq - 1);

	
	//create a second queue to see the seq increment in action
	int key2 = ftok("/tmp", 'B');
	int msqid2 = msgget(key2, IPC_CREAT | 0666);
	if (msqid2 == -1)
	{
		perror("msgget create failed");
		exit(EXIT_FAILURE);
	}

	ipc_identifier = (1) + seq * SEQ_MULTIPLIER;
	seq++;
	printf("Simulated IPC identifier for second queue: %d (seq = %d)\n",
		ipc_identifier, seq - 1);

	//cleanup
	msgctl(msqid, IPC_RMID, NULL);
	msgctl(msqid2, IPC_RMID, NULL);
	printf("Message queues cleaned up.\n");

	exit(EXIT_FAILURE);
}
	





