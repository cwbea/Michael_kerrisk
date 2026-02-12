#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "svshm_xfr.h"
#include "svshmsemun.h"

void errExit(const char *msg);
int initSemAvailable(int semid, int semNum);
int initSemInUse(int semid, int semNum);
int reserveSem(int semid, int semNum);
int releaseSem(int semid, int semNum);

int main(void)
{
	int semid, shmid;
	struct shmseg *shmp;
	union semun dummy;

	//create a semaphore with 2 sets
	semid = semget(SEM_KEY, 2, IPC_CREAT | OBJ_PERMS);
	if (semid == -1)
	{
		errExit("semget");
	}

	//initialize semaphores: writer starts available, reader waits
	if (initSemAvailable(semid, WRITE_SEM) == -1)
		errExit("initSemAvailable");
	if (initSemInUse(semid, READ_SEM) == -1)
		errExit("initSemInUse");

	//create shared memory segment
	shmid = shmget(SHM_KEY, sizeof(struct shmseg), IPC_CREAT | OBJ_PERMS);
	if (shmid == -1)
		errExit("shmget");

	//attach to shared memory
	shmp = shmat(shmid, NULL, 0);
	if (shmp == (void *) -1)
		errExit("shmat");

	printf("Writer setup complete.\n");
	
	int bytes, xfrs;

	//transfer data from stdin to shared memory
	for (xfrs = 0, bytes = 0; ; xfrs++, bytes += shmp->cnt)
	{
		//wait for permission to write
		if (reserveSem(semid, WRITE_SEM) == -1)
			errExit("reserveSem");

		//read a block from stdin into shared mem buffer
		shmp->cnt = read(STDIN_FILENO, shmp->buf, BUF_SIZE);
		if (shmp->cnt == -1)
			errExit("read");

		//give reader permission to read
		if (releaseSem(semid, READ_SEM) == -1)
			errExit("releaseSem");

		//if we reached EOF, exit the loop
		if (shmp->cnt == 0)
			break;
	}
		
	//wait until reader finishes reading the last block
	if (reserveSem(semid, WRITE_SEM) == -1)
		errExit("reserveSem");

	//remove the semaphore set
	if (semctl(semid, 0, IPC_RMID, dummy) == -1)
		errExit("semctl");

	//detach shared memory
	if (shmdt(shmp) == -1)
		errExit("shmdt");

	//remove shared memory segment
	if (shmctl(shmid, IPC_RMID, 0) == -1)
		errExit("shmctl");

	//print summary
	fprintf(stderr, "Writer: sent %d bytes (%d transfers)\n", bytes, xfrs);

	exit(EXIT_SUCCESS);
}
	

		

