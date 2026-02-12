#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
	const char *file = "ipcid.txt";
	int proj_ids[] = {1, 2, 3};

	if (access(file, F_OK) == -1)
	{
		perror("File does not exist");
		exit(EXIT_FAILURE);
	}


	for (int i = 0; i < 3; i++)
	{
		int proj_id = proj_ids[i];

		key_t key = ftok(file, proj_id);
		if (key == -1)
		{
			perror("ftok");
			exit(EXIT_FAILURE);
		}

		printf("Generated IPC key: %x\n", key);

		//create or get the msg queue
		int msgid = msgget(key, IPC_CREAT | 0666);
		if (msgid == -1)
		{
			perror("msgget");
			exit(EXIT_FAILURE);
		}

		printf("proj_id=%d, key=%x, msgid=%d\n", proj_id, key, msgid);
	}

	//clean up
	for (int i = 0; i < 3; i++)
	{
		int proj_id = proj_ids[i];
		key_t key =ftok(file, proj_id);
		int msgid = msgget(key, 0666);
		if (msgid != -1)
		{
			if (msgctl(msgid, IPC_RMID, NULL) == -1)
			{
				perror("msgctl remove");
			}
			else
			{
				printf("Removed message queue with proj_id=%d, "
					       "msgid=%d\n", proj_id, msgid);
			}
		}
	}

	exit(EXIT_SUCCESS);
}





