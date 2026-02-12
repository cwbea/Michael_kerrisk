#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>
#include "semun.h"

char *currTime(const char *format)
{
	static char buf[100];   //buffer to hold formatted time
	time_t t = time(NULL);  //get current time in seconds
	struct tm *tm_info = localtime(&t); //convert to local time
	strftime(buf, sizeof(buf), format, tm_info); 
	return buf;
}

void my_errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void my_usageErr(const char *msg1, const char *msg2)
{
	fprintf(stderr, "Usage: %s %s\n", msg1, msg2);
	exit(EXIT_FAILURE);
}


int my_getInt(char *str, int flags, char *name)
{
	(void) name;
	(void)flags;  //not used
	int value = atoi(str);
	return value;
}


int main(int argc, char *argv[])
{
	int semid;

	if (argc < 2 || argc > 3 || strcmp(argv[1], "--help") == 0)
		my_usageErr(argv[0], "init-value OR semid operation");

	//case 1: create and initialize semaphore
	if (argc == 2)
	{
		union semun arg;

		//create a private semaphore set with 1 semaphore
		semid = semget(IPC_PRIVATE, 1, S_IRUSR | S_IWUSR);
		if (semid == -1)
			my_errExit("semget");

		//set initial value using user input
		arg.val = my_getInt(argv[1], 0, "init-value");
		
		if (semctl(semid, 0, SETVAL, arg) == -1)
			my_errExit("semctl");

		printf("Semaphore ID = %d\n", semid);
	}

	//case 2: Perform operation on an existing semaphore
	else
	{
		struct sembuf sop; //defines the semaphore operation

		//get semaphore ID from user
		semid = my_getInt(argv[1], 0, "semid");

		sop.sem_num = 0; //use the first (and only) semaphore in the set
		sop.sem_op = my_getInt(argv[2], 0, "operation");
		sop.sem_flg = 0; //no special flags

		printf("%ld: about to semop at %s\n", (long)getpid(), currTime("%T"));
		
		if (semop(semid, &sop, 1) == -1)
			my_errExit("semop");
		
		printf("%ld: semop completed at %s\n", (long)getpid(), currTime("%T"));
	}

	exit(EXIT_SUCCESS);
}





