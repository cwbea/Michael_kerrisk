#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/sem.h>
#include <string.h>
#include "svshm_xfr.h"
#include "svshmsemun.h"

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int initSemAvailable(int semid, int semNum)
{
	union semun arg;
	arg.val = 1;
	return semctl(semid, semNum, SETVAL, arg);
}

int initSemInUse(int semid, int semNum)
{
	union semun arg;
	arg.val = 0;
	return semctl(semid, semNum, SETVAL, arg);
}

int reserveSem(int semid, int semNum)
{
	struct sembuf sops;
	sops.sem_num = semNum;
	sops.sem_op = -1;
	sops.sem_flg = 0;
	return semop(semid, &sops, 1);
}

int releaseSem(int semid, int semNum)
{
	struct sembuf sops;
	sops.sem_num = semNum;
	sops.sem_op = 1;
	sops.sem_flg = 0;
	return semop(semid, &sops, 1);
}

