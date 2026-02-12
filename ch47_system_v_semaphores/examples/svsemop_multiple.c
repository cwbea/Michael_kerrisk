#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <unistd.h>
#include "semun.h"

void errExit(const char *msg)
{
	int saved_errno = errno;
	fprintf(stderr, "%s: %s\n", msg, strerror(saved_errno));
	exit(EXIT_FAILURE);
}

int main(void)
{
	key_t key;
	int semid;
	int nsems = 3;
	unsigned short values[3]; //array to hold semaphore initial values
	union semun arg; //union required by semctl
	struct sembuf sops[3]; //array of operations

	//generate a key based on a file and project ID
	key = ftok(".", 'S');
	if (key == -1)
		errExit("ftok");

	//create a new semaphore set of 3 semaphores (or get it if it already exists)
	semid = semget(key, nsems, IPC_CREAT | 0666);
	if (semid == -1)
		errExit("semget");

	printf("Semaphore set created with ID = %d\n", semid);

	//initialize each semaphore to some values
	values[0] = 1;
	values[1] = 0;
	values[2] = 0;

	//pass the array to semctl
	arg.array = values;

	if (semctl(semid, 0, SETALL, arg) == -1)
		errExit("semctl-SETALL");

	printf("Semaphore values initialized successfully!\n");

	//define operations 
	sops[0].sem_num = 0;
	sops[0].sem_op = -1; //subtract 1 from semaphore 0
	sops[0].sem_flg = 0;	

	sops[1].sem_num = 1;
	sops[1].sem_op = 2; //add 2 to semaphore 1
	sops[1].sem_flg = 0;

	sops[2].sem_num = 2;
	sops[2].sem_op = 0; //wait until semaphore 2 == 0
	sops[2].sem_flg = IPC_NOWAIT;  //but don't block

	if (semop(semid, sops, 3) == -1)
	{
		if (errno == EAGAIN)
			printf("Operation would have blocked\n");
		else
			errExit("semop");
	}
	else
	{
		printf("semop operations completed successfully!\n");
	}
	
	//cleanup the semaphore set
	if (semctl(semid, 0, IPC_RMID) == -1)
		errExit("semctl-IPC_RMID");
	else
		printf("Semaphore set removed successfully.\n");

	
	exit(EXIT_SUCCESS);
}


