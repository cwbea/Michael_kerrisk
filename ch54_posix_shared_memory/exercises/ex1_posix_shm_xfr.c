#include "ex1_posix_shm_xfr.h"

sem_t *createSemaphore(const char *name, unsigned int value)
{
	sem_t *sem;

	sem = sem_open(name, O_CREAT | O_EXCL, OBJ_PERMS, value);
	if (sem == SEM_FAILED)
		errExit("sem_open-create");

	return sem;
}

sem_t *openSemaphore(const char *name)
{
	sem_t *sem;

	sem = sem_open(name, 0);
	if (sem == SEM_FAILED)
		errExit("sem_open");

	return sem;
}

void waitSemaphore(sem_t *sem)
{
	if (sem_wait(sem) == -1)
		errExit("sem_wait");
}

void postSemaphore(sem_t *sem)
{
	if (sem_post(sem) == -1)
		errExit("sem_post");
}

void closeSemaphore(sem_t *sem)
{
	if (sem_close(sem) == -1)
		errExit("sem_close");
}

void unlinkSemaphore(const char *name)
{
	if (sem_unlink(name) == -1)
		errExit("sem_unlink");
}


