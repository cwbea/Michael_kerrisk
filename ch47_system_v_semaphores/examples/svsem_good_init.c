#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <sys/stat.h>
#include <unistd.h>
#include "semun.h"

void usageErr(const char *progName)
{
	fprintf(stderr, "Usage: %s sem-op\n", progName);
	exit(EXIT_FAILURE);
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void fatal(const char *msg)
{
	fprintf(stderr, "FATAL: %s\n", msg);
	exit(EXIT_FAILURE);
}


int main(int argc, char *argv[])
{
	int semid, key, perms;
	struct sembuf sops[2]; //array for semaphore operations, we use only 1 here
	
	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr(argv[0]);

	key = 12345;
	perms = S_IRUSR | S_IWUSR;

	//create a new semaphore set with one semaphore
	semid = semget(key, 1, IPC_CREAT | IPC_EXCL | perms);
	if (semid != -1)
	{
		union semun arg;
		struct sembuf sop;

		arg.val = 0;  //initialize semaphore value to 0
		if (semctl(semid, 0, SETVAL, arg) == -1)
			errExit("semctl - initialize");

		//perform a dummy operation to set sem_otime (time of last semop)
		//this dummy operation ensures the semaphore's internal time is updated
		//which signals to other processes that the sem has been properly 
		//initialized and ready to use.
		sop.sem_num = 0;
		sop.sem_op = 0;
		sop.sem_flg = 0;
		if (semop(semid, &sop, 1) == -1)
			errExit("semop - dummy operation");
	}
	else    //if semaphore already exists
	{
		if (errno != EEXIST)  //if it failed for other reasons
			errExit("semget - create");

		//connect to existing semaphore
		const int MAX_TRIES = 10;
		int j;
		union semun arg;
		struct semid_ds ds;

		semid = semget(key, 1, perms); //get existing semaphore ID
		if (semid == -1)
			errExit("semget - connect");

		//wait for it to be initialized by the other process
		arg.buf = &ds;
		for (j = 0; j < MAX_TRIES; j++)
		{
			if (semctl(semid, 0, IPC_STAT, arg) == -1)
				errExit("semctl - status check");

			if (ds.sem_otime != 0)   //has it been initialised
				break;           //yes -> stop waiting
			sleep(1);                // no -> wait one second
		}

		if (ds.sem_otime == 0)  
			fatal("Existing semaphore not initialized");
	}

	//now perform the operation given by the user
	sops[0].sem_num = 0;
	sops[0].sem_op = atoi(argv[1]);
	sops[0].sem_flg = 0;

	if (semop(semid, sops, 1) == -1)
		errExit("semop - user operation");

	printf("Semaphore operation %d completed successfully.\n", sops[0].sem_op);

	exit(EXIT_SUCCESS);
}

	












