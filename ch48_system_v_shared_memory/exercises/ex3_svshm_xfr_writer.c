#include "tlpi_hdr.h"
#include "semun.h"
#include "ex3_svshm_xfr.h"
#include "binary_sems.h"
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>

int main(void)
{
	int semid, shmid;
	int bytes, xfrs;
	struct shmseg *shmp;
	union semun dummy;

	//create sem set and initialize each sem
	semid = semget(SEM_KEY, 2, IPC_CREAT | OBJ_PERMS);
	if (semid == -1)
		errExit("semget");

	//init WRITE_SEM to 1 (available)
	if (initSemAvailable(semid, WRITE_SEM) == -1)
		errExit("initSemAvailable");

	//init READ_SEM to 0 (in use)
	if (initSemInUse(semid, READ_SEM) == -1)
		errExit("initSemInUse");
	
	//create shared memory segment
	shmid = shmget(SHM_KEY, sizeof(struct shmseg), IPC_CREAT | OBJ_PERMS);
	if (shmid == -1)
		errExit("shmget");

	//attach shared memory segment to our address space
	shmp = shmat(shmid, NULL, 0);
	if (shmp == (void *) -1)
		errExit("shmat");

	//transfer blocks of data from stdin to shared memory
	for (xfrs = 0, bytes = 0; ; xfrs++, bytes += shmp->cnt)
	{
		//wait for our turn: reserve WRITE_SEM)
		//writer is using semaphore now
		if (reserveSem(semid, WRITE_SEM) == -1)
			errExit("reserveSem");

		//read data from stdin into shared memory buffer
		shmp->cnt = read(STDIN_FILENO, shmp->buf, BUF_SIZE);
		if (shmp->cnt == -1)
			errExit("read");

		//give reader a turn: release READ_SEM
		if (releaseSem(semid, READ_SEM) == -1)
			errExit("releaseSem");

		// EOF reached
		if (shmp->cnt == 0)
			break;
	}

	//wait for reader to finish
	if (reserveSem(semid, WRITE_SEM) == -1)
		errExit("reserveSem");

	if (semctl(semid, 0, IPC_RMID, dummy) == -1)
		errExit("semctl");

	if (shmdt(shmp) == -1)
		errExit("shmdt");

	if (shmctl(shmid, IPC_RMID, 0) == -1)
		errExit("shmctl");

	fprintf(stderr, "Sent %d bytes (%d transfers)\n", bytes, xfrs);

	exit(EXIT_SUCCESS);
}
