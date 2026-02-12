#include "svshm_xfr.h"
#include <unistd.h>

void errExit(const char *message);
int reserveSem(int semid, int semNum);
int releaseSem(int semid, int semNum);

int main(void)
{
	int semid, shmid;
	struct shmseg *shmp;

	//get ID for sem set and shared memory created by writer
	semid = semget(SEM_KEY, 0, 0);
	if (semid == -1)
		errExit("semget");

	shmid = shmget(SHM_KEY, 0, 0);
	if (shmid == -1)
		errExit("shmget");

	//attach the shared memory in read only mode
	shmp = shmat(shmid, NULL, SHM_RDONLY);
	if (shmp == (void *) -1)
		errExit("shmat");

	int xfrs, bytes;
	
	//transfer blocks of data from shared memory to stdout
	for (xfrs = 0, bytes = 0; ; xfrs++)
	{
		//wait until reader has permission
		if (reserveSem(semid, READ_SEM) == -1)
			errExit("reserveSem");

		//check for EOF
		if (shmp->cnt == 0)
			break;
	

		//write the block to stdout
		bytes += shmp->cnt;
		if (write(STDOUT_FILENO, shmp->buf, shmp->cnt) != shmp->cnt)
			errExit("partial/failed write");

		//signal writer that it can write next block
		if (releaseSem(semid, WRITE_SEM) == -1)
			errExit("releaseSem");
	}

	//detach from shared memory
	if (shmdt(shmp) == -1)
		errExit("shmdt");

	//give writer one more turn, so it can clean up semaphores
	if (releaseSem(semid, WRITE_SEM) == -1)
		errExit("releaseSem");

	//print summary
	fprintf(stderr, "Reader: Received %d bytes (%d transfers)\n", bytes, 
		       						     xfrs);
	
	exit(EXIT_SUCCESS);
}	


