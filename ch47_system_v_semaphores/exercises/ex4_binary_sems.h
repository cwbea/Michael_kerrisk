#ifndef EX4_BINARY_SEMS_H
#define EX4_BINARY_SEMS_H

#include <sys/types.h>
#include <sys/sem.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

extern int bsUseSemUndo;
extern int bsRetryOnEintr;

int initSemAvailable(int semId, int semNum);
int initSemInUse(int semId, int semNum);
int reserveSemNB(int semId, int semNum);
int releaseSem(int semId, int semNum);

#endif
