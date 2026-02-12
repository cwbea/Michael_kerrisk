#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/stat.h>

void usageError(const char *progName, const char *msg)
{
	if (msg != NULL)
		fprintf(stderr, "%s", msg);
	fprintf(stderr, "Usage: %s [-cx] {-f pathname | -k key | -p} [octal-perms]\n",
			progName);
	fprintf(stderr, " -c Use IPC_CREAT flag\n");
	fprintf(stderr, " -x Use IPC_EXCL flag\n");
	fprintf(stderr, " -f pathname  Generate key using ftok()\n");
	fprintf(stderr, " -k key       Use 'key' as key\n");
	fprintf(stderr, " -p           Use IPC_PRIVATE key\n");
	exit(EXIT_FAILURE);
}

void removeQueue(int msqid)
{
	if (msgctl(msqid, IPC_RMID, NULL) == -1)
	{
		perror("Failed to remove message queue");
		exit(EXIT_FAILURE);
	}

	printf("Message queue %d removed successfully\n", msqid);
}


int main(int argc, char *argv[])
{
	int flags = 0;
	int msqid;
	int opt;
	unsigned int perms;
	key_t key;
	long lkey;
	int numKeyFlags = 0;
	int removeFlag = 0;

	while ((opt = getopt(argc, argv, "cf:k:pxr")) != -1)
	{
		switch (opt) 
		{
			case 'c':
				flags |= IPC_CREAT;
				break;
			case 'x':
				flags |= IPC_EXCL;
				break;
			case 'f':
				key = ftok(optarg, 1);
				if (key == -1)
				{
					perror("ftok failed");
					exit(EXIT_FAILURE);
				}

				numKeyFlags++;
				break;
			case 'k':
				lkey = strtol(optarg, NULL, 0);
				key = (key_t)lkey;
				numKeyFlags++;
				break;
			case 'p':
				key = IPC_PRIVATE;
				numKeyFlags++;
				break;
			case 'r':
				removeFlag = 1;
				break;
			default:
				usageError(argv[0], "Bad option\n");
		}
	}

	if (numKeyFlags != 1)
		usageError(argv[0], "Exactly one of -f, -k or -p must be supplied\n");

	//set permissions: default to rw for user if not supplied
	if (optind == argc)
		perms = S_IRUSR | S_IWUSR;
	else
		perms = strtol(argv[optind], NULL, 8);

	//create (or access) the msg queue
	msqid = msgget(key, flags | perms);
	if (msqid == -1)
	{
		perror("msgget failed");
		exit(EXIT_FAILURE);
	}

	printf("Message queue ID: %d\n", msqid);

	//optionally remove the queue
	if (removeFlag)
		removeQueue(msqid);

	exit(EXIT_SUCCESS);
}
	



