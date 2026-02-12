#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/sem.h>
#include "ex7_svmsg_ls.h"

void listSemaphores(void)
{
	int maxid, semid;
	struct semid_ds ds;
	struct seminfo info;
	union semun arg;

	//get the max index of sem sets
	arg.__buf = &info;
	maxid = semctl(0, 0, SEM_INFO, arg);
	if (maxid == -1)
	{
		perror("semctl-SEM_INFO");
		exit(EXIT_FAILURE);
	}

	printf("Index	ID	KEY		#Semaphores\n");

	//loop through all possible semaphore set IDs
	for (int i = 0; i <= maxid; i++)
	{
		arg.buf = &ds;
		semid = semctl(i, 0, SEM_STAT, arg);
		if (semid == -1)
		{
			if (errno != EINVAL && errno != EACCES)
				perror("semctl-SEM_STAT");
			continue;  //skip invalid or inaccessible IDs
		}

		printf("%4d  %8d  0x%08lx  %7lu\n", i, semid,
			 (unsigned long) arg.buf->sem_perm.__key,
		 	 (unsigned long) arg.buf->sem_nsems);
	}
}	



