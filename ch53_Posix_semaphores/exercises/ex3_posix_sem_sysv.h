#ifndef POSIX_SEM_SYSV_H
#define POSIX_SEM_SYSV_H

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

//POSIX-style semaphore structure wrapper
typedef struct
{
	int semid;         //system v semaphore identifier
	int initialized;   //flag: 1 if valid, 0 if not
} my_sem_t;

//special return value for failure (like SEM_FAILED)
#define MY_SEM_FAILED ((my_sem_t *) 0)

//union for semctl operations - required by system v
union semun
{
	int val;		//value for SETVAL
	struct semid_ds *buf;	//Buffer for IPC_STAT, IPC_SET
	unsigned short *array;	//Array for GETALL, SETALL
};

/* Function prototypes */
int my_sem_init(my_sem_t *sem, int pshared, unsigned int value);
int my_sem_wait(my_sem_t *sem);
int my_sem_post(my_sem_t *sem);
int my_sem_destroy(my_sem_t *sem);
int my_sem_getvalue(my_sem_t *sem, int *sval);

#endif
