#include "ex5_event_flag.h"

int main()
{
	int semid;
	key_t key = 1234;

	semid = semget(key, 1, IPC_CREAT | 0666);
	if (semid == -1)
	{
		perror("semget failed");
		exit(EXIT_FAILURE);
	}

	union semun arg;
	arg.val = FLAG_CLEAR;
	if (semctl(semid, 0, SETVAL, arg) == -1)
	{
		perror("semctl SETVAL failed");
		exit(EXIT_FAILURE);
	}

	printf("Initial flag state: %d\n", getFlagState(semid, 0));

	setEventFlag(semid, 0);
	printf("After setEventFlag: %d\n", getFlagState(semid, 0));

	clearEventFlag(semid, 0);
	printf("After clearEventFlag: %d\n", getFlagState(semid, 0));

	waitForEventFlag(semid, 0);
	printf("After waitForEventFlag: %d\n", getFlagState(semid, 0));

	return 0;
}
