#ifndef SEMUN_H
#define SEMUN_H

#include <sys/types.h>
#include <sys/sem.h>

union semun
{
	int val;            //SETVAL
	struct semid_ds *buf; //IPC_STAT, IPC_SET
	unsigned short *array; //GETALL, SETALL
};

#endif
