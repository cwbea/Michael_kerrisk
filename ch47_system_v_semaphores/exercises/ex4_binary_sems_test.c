#include "ex4_binary_sems.h"
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>

int main()
{
	int semId;

	//create a semaphore set with 1 semaphore
	semId = semget(IPC_PRIVATE, 1, 0666 | IPC_CREAT);
	if (semId == -1)
	{
		perror("semget");
		exit(EXIT_FAILURE);
	}

	//initialize semaphore to available (1)
	if (initSemAvailable(semId, 0) == -1)
	{
		perror("initSemAvailable");
		exit(EXIT_FAILURE);
	}

	//reserve the semaphore (decrement)
	reserveSemNB(semId, 0);

	//critical section simulated by sleep
	sleep(1);

	//release the semaphore (increment)
	releaseSem(semId, 0);

	//remove semaphore set
	semctl(semId, 0, IPC_RMID);

	return 0;
}
	
