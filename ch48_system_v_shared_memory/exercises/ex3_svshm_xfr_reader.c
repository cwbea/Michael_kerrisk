#include "tlpi_hdr.h"
#include "ex3_svshm_xfr.h"
#include "binary_sems.h"
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>
#include <stdio.h>

int main(void)
{
	int semid, shmid;
	int xfrs, bytes;
	struct shmseg *shmp;

	//get IDs for existing semaphore set and shared memory
	semid = semget(SEM_KEY, 0, 0);
	if (semid == -1)
		errExit("semget");

	shmid = shmget(SHM_KEY, 0, 0);
	if (shmid == -1)
		errExit("shmget");

	//attach shared memory segment in reader's virtual address space
	//in read-only mode, so reader cant accidentally modify shared memory
	shmp = shmat(shmid, NULL, SHM_RDONLY);
	if (shmp == (void *) -1)
		errExit("shmat");

	//transfer chunks from shared memory to stdout
	for (xfrs = 0, bytes = 0; ; xfrs++)
	{
		//wait for our turn: reserve READ_SEM
		if (reserveSem(semid, READ_SEM) == -1)
			errExit("reserveSem");

		//writer encountered EOF
		if (shmp->cnt == 0)
			break;

		//write data to stdout
		bytes += shmp->cnt;
		if (write(STDOUT_FILENO, shmp->buf, shmp->cnt) != shmp->cnt)
			errExit("partial/failed write");

		//give writer a turn: release WRITE_SEM
		if (releaseSem(semid, WRITE_SEM) == -1)
			errExit("releaseSem");
	}

	//detach shared memory from reader's address space
	if (shmdt(shmp) == -1)
		errExit("shmdt");

	//give writer one last turn, so it can clean up
	if (releaseSem(semid, WRITE_SEM) == -1)
		errExit("releaseSem");

	fprintf(stderr, "Received %d bytes (%d transfers)\n", bytes, xfrs);
	
	exit(EXIT_SUCCESS);
}




