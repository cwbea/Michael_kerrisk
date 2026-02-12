#ifndef BINARY_SEMS_H
#define BINARY_SEMS_H

#include <sys/types.h>
#include <sys/sem.h>
#include <stdarg.h>
#include <stddef.h>

typedef int Boolean;
#define TRUE 1
#define FALSE 0

//flag controlling semaphore behavior
extern Boolean bUseSemUndo;
extern Boolean bsRetryOnEintr;

//prototypes for binary semaphore functions
int initSemAvailable(int semId, int semNum);

int initSemInUse(int semId, int semNum);

int reserveSem(int semId, int semNum);

int releaseSem(int semId, int semNum);

//helper functions
void errExit(const char *format, ...);

void usage(const char *format, ...);

int parseInt(const char *str, int *out);

#endif
