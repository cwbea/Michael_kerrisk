#ifndef EX5_EVENT_FLAG_H
#define EX5_EVENT_FLAG_H

#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <errno.h>
#include <stdlib.h>

#define FLAG_CLEAR 1
#define FLAG_SET 0

union semun
{
	int val;           //for SETVAL
	struct semid_ds *buf; //for IPC_STAT, IPC_SET
	unsigned short *array; //for GETALL, SETALL
};

void setEventFlag(int semid, int semnum);
void clearEventFlag(int semid, int semnum);
void waitForEventFlag(int semid, int semnum);
int getFlagState(int semid, int semnum);


#endif
