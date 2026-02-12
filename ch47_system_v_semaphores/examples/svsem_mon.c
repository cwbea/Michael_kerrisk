#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <time.h>
#include "semun.h"

void usage(const char *prog)
{
	fprintf(stderr, "Usage: %s semid\n", prog);
	exit(EXIT_FAILURE);
}

int parse_int(const char *s, int flags, const char *name)
{
	(void) flags;

	char *endptr;
	long val = strtol(s, &endptr, 0);
	if (*endptr != '\0')
	{
		fprintf(stderr, "Invalid integer for %s: %s\n", name, s);
		exit(EXIT_FAILURE);
	}

	return (int)val;
}

void err_exit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	struct semid_ds ds;
	union semun arg, dummy;
	int semid, j;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usage(argv[0]);

	semid = parse_int(argv[1], 0, "semid");

	//retrieve and display semaphore set info
	arg.buf = &ds;
	if (semctl(semid, 0, IPC_STAT, arg) == -1)
		err_exit("semctl IPC_STAT");

	printf("Semaphore last changed: %s", ctime(&ds.sem_ctime));
	printf("Last semop() operation: %s", ctime(&ds.sem_otime));

	//display each semaphore's current values
	arg.array = calloc(ds.sem_nsems, sizeof(arg.array[0]));
	if (arg.array == NULL)
		err_exit("calloc");

	//get all semaphore values
	if (semctl(semid, 0, GETALL, arg) == -1)
		err_exit("semctl GETALL");

	printf("Sem #	value	SEMPID	SEMCNT	SEMZCNT\n");  
	for (j = 0; j < (long)ds.sem_nsems; j++)
	{
		printf("%4d  %5d  %6d  %7d  %7d\n",
				j,
				arg.array[j],
				semctl(semid, j, GETPID, dummy),
				semctl(semid, j, GETNCNT, dummy),
				semctl(semid, j, GETZCNT, dummy));
	}

	free(arg.array);
	exit(EXIT_SUCCESS);
}

