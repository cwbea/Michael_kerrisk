#include "ex3_posix_sem_sysv.h"
#include <stdio.h>


//initialize an unnamed semaphore (like sem_init)
int my_sem_init(my_sem_t *sem, int pshared, unsigned int value)
{
	union semun arg;
	key_t key;

	//validate input parameters
	if (sem == NULL)
	{
		errno = EINVAL;
		return -1;
	}
	
	//generate a unique key for this semaphore using IPC_PRIVATE
	//IPC_PRIVATE creates a new unique semaphore not accessible by key
	key = IPC_PRIVATE;

	//create a system v semaphore set with 1 semaphore
	sem->semid = semget(key, 1, IPC_CREAT | IPC_EXCL | 0600);
	if (sem->semid == -1)
	{
		return -1;
	}
	
	//set the initial value of the semaphore (at index 0)
	arg.val = value;
	if (semctl(sem->semid, 0, SETVAL, arg) == -1)
	{
		//cleanup: remove semaphore if initialisation fails
		semctl(sem->semid, 0, IPC_RMID);
		return -1;
	}

	//mark semaphore as initialised and valid
	sem->initialized = 1;

	return 0;
}

	
int my_sem_wait(my_sem_t *sem)
{
	struct sembuf sb;

	if (sem == NULL || sem->initialized != 1)
	{
		errno = EINVAL;
		return -1;
	}

	//configure the semaphore operation
	sb.sem_num = 0;
	sb.sem_op = -1;
	sb.sem_flg = 0;

	//perform the operation using semop()
	//blocks if semaphore value is currently 0
	//returns when semaphore value becomes > 0, then decrements
	while (semop(sem->semid, &sb, 1) == -1)
	{
		//handle interrupted system call (e.g by signal)
		if (errno == EINTR)
		{
			continue;
		}

		return -1;   //real error occurred
	}

	return 0;
}

int my_sem_post(my_sem_t *sem)
{
	struct sembuf sb;

	if (sem == NULL || sem->initialized != 1)
	{
		errno = EINVAL;
		return -1;
	}

	//configure the semaphore operation
	sb.sem_num = 0;
	sb.sem_op = 1;
	sb.sem_flg = 0;

	//NEVER blocks, always succeeds immediately
	//if processes are waiting, kernel wakes one of them
	if (semop(sem->semid, &sb, 1) == -1)
	{
		return -1;
	}

	return 0;   //success
}

int my_sem_destroy(my_sem_t *sem)
{
	if (sem == NULL || sem->initialized != -1)
	{
		errno = EINVAL;
		return -1;
	}

	if (semctl(sem->semid, 0, IPC_RMID) == -1)
	{
		return -1;
	}

	//mark semaphore as no longer initialized/valid
	//prevents double-destroy or use-after-destroy-bugs
	sem->initialized = 0;
	sem->semid = -1;    //invalidate the ID as well

	return 0;
}

int my_sem_getvalue(my_sem_t *sem, int *sval)
{
	if (sem == NULL || sem->initialized != 1 || sval == NULL)
	{
		errrno = EINVAL;
		return -1;
	}

	int val = semctl(sem->semid, 0, GETVAL);
	if (val == -1)
	{
		return -1;
	}

	*sval = val;

	return 0;
}
