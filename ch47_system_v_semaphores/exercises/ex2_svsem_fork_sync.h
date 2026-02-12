#ifndef EX2_SVSEM_FORK_SYNC_H
#define EX2_SVSEM_FORK_SYNC_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <errno.h>
#include <time.h>

#define SEM_KEY 0x1234 //arbitrary key for semaphore

const char *currTime(const char *format)
{
	static char buf[100];
	time_t t = time(NULL);
	strftime(buf, sizeof(buf), format, localtime(&t));
	return buf;
}

int createSemaphore()
{
	int semid = semget(SEM_KEY, 1, IPC_CREAT | 0600); //1 sem, r/w for user
	if (semid == -1)
	{
		perror("semget");
		exit(EXIT_FAILURE);
	}
	
	//init sem to 0
	if (semctl(semid, 0, SETVAL, 0) == -1)
	{
		perror("semctl");
		exit(EXIT_FAILURE);
	}

	return semid;
}

#endif
