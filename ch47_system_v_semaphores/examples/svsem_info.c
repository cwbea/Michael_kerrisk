#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/sem.h>
#include <unistd.h>
#include "semun.h"

void errExit(const char *msg)
{
	int savedErrno = errno;
	fprintf(stderr, "%s: %s\n", msg, strerror(savedErrno));
	exit(EXIT_FAILURE);
}

int main(void)
{
	struct seminfo info;
	union semun arg;

	arg.__buf = &info;

	//query system-wide semaphore information
	int s = semctl(0, 0, SEM_INFO, arg);
	if (s == -1)
		errExit("semctl(SEM_INFO)");

	printf("Maximum ID index = %d\n", s);
	printf("semmni (max # of semaphore sets) = %d\n", info.semmni);
	printf("semmns (max # of semaphores system-widw) = %d\n", info.semmns);
	printf("semusz (# of semaphore sets currently existing) = %d\n", info.semusz);
	printf("semaem (total # of semaphores currently existing) = %d\n", info.semaem);

	return EXIT_SUCCESS;
}
