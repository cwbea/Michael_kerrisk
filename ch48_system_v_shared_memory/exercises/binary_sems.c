#include "binary_sems.h"
#include "semun.h"

Boolean bsUseSemUndo = 0;   //false by default
Boolean bsRetryOnEintr = 1; //true by default

//initialize semaphore to 1 (available)
//so reserveSem() can decrement to take it
int initSemAvailable(int semId, int semNum)
{
	union semun arg;
	arg.val = 1;
	return semctl(semId, semNum, SETVAL, arg);
}

//initialize semaphore to 0 (in use)
//so reserveSem() can't take it while it's in use
//reserveSem() would block until it becomes available
int initSemInUse(int semId, int semNum)
{
	union semun arg;
	arg.val = 0;
	return semctl(semId, semNum, SETVAL, arg);
}

int reserveSem(int semId, int semNum)
{
	struct sembuf sops;
	sops.sem_num = semNum;
	sops.sem_op = -1;
	sops.sem_flg = bsUseSemUndo ? SEM_UNDO : 0; //undo if requested
	
	while (semop(semId, &sops, 1) == -1)
	{
		if (errno != EINTR || !bsRetryOnEintr)
			return -1;
	}

	return 0;
}

int releaseSem(int semId, int semNum)
{
	struct sembuf sops;
	sops.sem_num = semNum;
	sops.sem_op = 1;
	sops.sem_flg = bsUseSemUndo ? SEM_UNDO : 0;
	return semop(semId, &sops, 1);
}


