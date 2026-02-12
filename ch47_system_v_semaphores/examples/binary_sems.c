#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/sem.h>
#include "binary_sems.h"

Boolean bsUseSemUndo = FALSE;
Boolean bsRetryOnEintr = TRUE;

void errExit(const char *format, ...)
{
	va_list argList;
	fprintf(stderr, "ERROR: ");
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);
	fprintf(stderr, ": %s\n", strerror(errno));
	exit(EXIT_FAILURE);
}

void usage(const char *format, ...)
{
	va_list argList;
	fprintf(stderr, "Usage error: ");
	va_start(argList, format);
	vfprintf(stderr, format, argList);
	va_end(argList);
	fputc('\n', stderr);
	exit(EXIT_FAILURE);
}

int  parseInt(const char *str, int *out)
{
	char *endptr;
	long val = strtol(str, &endptr, 10);
	if (*endptr != '\0' || errno == ERANGE)
	{
		return -1;
	}

	*out = (int)val;
	return 0;
}

int initSemAvailable(int semId, int semNum)
{
	union semun arg;
	arg.val = 1;
	return semctl(semId, semNum, SETVAL, arg);
}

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
	sops.sem_flg = bsUseSemUndo ? SEM_UNDO : 0;

	//retry if interrupted by a signal (EINTR) and bsRetryOnEintr is TRUE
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
	sops.sem_op = +1;
	sops.sem_flg = bsUseSemUndo ? SEM_UNDO : 0;
	
	return semop(semId, &sops, 1);
}
