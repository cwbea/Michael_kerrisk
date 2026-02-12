#ifndef BINARY_SEMS_H
#define BINARY_SEMS_H

#include <sys/types.h>
#include <sys/sem.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

//Global flags controlling behavior
typedef int Boolean;
extern Boolean bUseSemUndo;    //use SEM_UNDO
extern Boolean bsRetryOnEintr; //Retry if semop() interrupted by signal

//Binary semaphore operations
int initSemAvailable(int semId, int semNum);
int initSemInUse(int semId, int semNum);
int reserveSem(int semId, int semNum);
int releaseSem(int semId, int semNum);

#endif

