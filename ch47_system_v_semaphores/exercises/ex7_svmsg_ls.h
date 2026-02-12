#ifndef EX7_SVMSG_LS_H
#define EX7_SVMSG_LS_H

#include <sys/types.h>
#include <sys/sem.h>

void listSemaphores(void);

//for smctl
union semun
{
	int val;             //SETVAL
	struct semid_ds *buf;//IPC_STAT, IPC_SET 
	unsigned short *array;//GETALL, SETALL
	struct seminfo *__buf;//SEM_INFO
};


#endif

