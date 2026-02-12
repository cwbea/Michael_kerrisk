#include "ex5_event_flag.h"


void setEventFlag(int semid, int semnum)
{
	struct sembuf op;

	op.sem_num = semnum;
	op.sem_op = -1;
	op.sem_flg = 0;

	if (semop(semid, &op, 1) == -1)
	{
		perror("setEventFlag failed");
		exit(EXIT_FAILURE);
	}
}

void clearEventFlag(int semid, int semnum)
{
	struct sembuf op;

	op.sem_num = semnum;
	op.sem_op = 1;
	op.sem_flg = 0;

	if (semop(semid, &op, 1) == -1)
	{
		perror("clearEventFlag failed");
		exit(EXIT_FAILURE);
	}
}

void waitForEventFlag(int semid, int semnum)
{
	struct sembuf op;

	op.sem_num = semnum;
	op.sem_op = -1;
	op.sem_flg = 0;

	if (semop(semid, &op, 1) == -1)
	{
		perror("waitForEventFlag failed");
		exit(EXIT_FAILURE);
	}
}

int getFlagState(int semid, int semnum)
{
	int val;

	val = semctl(semid, semnum, GETVAL);
	if (val == -1)
	{
		perror("getFlagState failed");
		exit(EXIT_FAILURE);
	}

	return (val == 0) ? 1 : 0;
}


