#ifndef SVSHMSEMUN_H
#define SVSHMSEMUN_H

#include <sys/sem.h>

union semun
{
	int val;               //SETVAL
	struct semid_ds *buf; //IPC_STAT, IPC_SET
	unsigned short *array; //GETALL, SETALL
	struct seminfo *__buf; //IPC_INFO
};

#endif
