//Note 
//while using ex1_svsem_op.c with this program
//pass a dummy second second operation,
//in case of one operation
//e.g ./ex1_svsem_op 9 0+1n,0+0n



#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/sem.h>
#include <errno.h>

union semun
{
	int val;
	struct semid_ds *buf;
	unsigned short *array;
};

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <semid> <value>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int semid = atoi(argv[1]);
	int value = atoi(argv[2]);

	union semun arg;
	arg.val = value;
	
	if (semctl(semid, 0, SETVAL, arg) == -1)
	{
		perror("semctl");
		exit(EXIT_FAILURE);
	}

	printf("Semaphore %d initialized to %d\n", semid, value);

	exit(EXIT_SUCCESS);
}

