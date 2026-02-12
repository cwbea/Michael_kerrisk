#include "ex4_binary_sems.h"

int bsUseSemUndo = FALSE;
int bsRetryOnEintr = TRUE;

union semun
{
	int val;
	struct semid_ds *buf;
	unsigned short *array;
};

//initialize semaphore to 1 (means "available")
int initSemAvailable(int semId, int semNum)
{
	union semun arg;
	arg.val = 1;
	return semctl(semId, semNum, SETVAL, arg);
}

//initialize semaphore to 0 (means in "use")
int initSemInUse(int semId, int semNum)
{
	union semun arg;
	arg.val = 0;
	return semctl(semId, semNum, SETVAL, arg);
}

//reserve semaphore - decrement it by 1 without blocking
int reserveSemNB(int semId, int semNum)
{
	struct sembuf sops;

	sops.sem_num = semNum;
	sops.sem_op = -1;
	sops.sem_flg = (bsUseSemUndo ? SEM_UNDO : 0) | IPC_NOWAIT;

	
	if (semop(semId, &sops, 1) == -1)
	{
		if (errno == EAGAIN) //semaphore unavailable
			return 1;    //indicate failure without blocking
		else
			return -1;   //other errors
	}

	return 0;
}

//release semaphore - increment it by 1
int releaseSem(int semId, int semNum)
{
	struct sembuf sops;

	sops.sem_num = semNum;
	sops.sem_op = 1;
	sops.sem_flg = bsUseSemUndo ? SEM_UNDO : 0;

	return semop(semId, &sops, 1);
}
