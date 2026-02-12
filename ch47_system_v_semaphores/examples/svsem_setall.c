#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <unistd.h>
#include "semun.h"

void usageErr(const char *msg)
{
	fprintf(stderr, "Usage error: %s\n", msg);
	exit(EXIT_FAILURE);
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void cmdLineErr(const char *msg)
{
	fprintf(stderr, "Command-line error: %s\n", msg);
	exit(EXIT_FAILURE);
}

int getInt(const char *arg, int flags, const char *name)
{
	(void) flags;

	char *endptr;
	long val;

	val = strtol(arg, &endptr, 10);
	if (*endptr != '\0')
	{
		fprintf(stderr, "Invalid integer for %s: %s\n", name, arg);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}


int main(int argc, char *argv[])
{
	struct semid_ds ds;
	union semun arg;
	int semid;

	if (argc < 3 || strcmp(argv[1], "--help") == 0)
		usageErr("Usage: ./program semid val...\n");

	semid = getInt(argv[1], 0, "semid");

	//get info about the semaphore set 
	arg.buf = &ds;

	if (semctl(semid, 0, IPC_STAT, arg) == -1)
		errExit("semctl");

	printf("Semaphore set contains %ld semaphores\n", (long)ds.sem_nsems);

	//check if user gave the right number of values
	if ((long)ds.sem_nsems != argc - 2)
		cmdLineErr("Number of values does not match number of semaphores.\n");

	//allocate space for semaphore values
	arg.array = calloc(ds.sem_nsems, sizeof(arg.array[0]));
	if (arg.array == NULL)
		errExit("calloc");

	//copy user provided values into the array
	for (int j = 2; j < argc; j++)
		arg.array[j - 2] = getInt(argv[j], 0, "val");

	//set all semaphore values in the kernel
	if (semctl(semid, 0, SETALL, arg) == -1)
		errExit("semctl-SETAL");

	printf("Semaphore values changed successfully (PID=%ld)\n", (long)getpid());
	exit(EXIT_SUCCESS);
}


