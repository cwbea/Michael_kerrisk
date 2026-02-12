#ifndef EX1_EVENT_FLAGS_H
#define EX1_EVENT_FLAGS_H

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdlib.h>
#include <stdio.h>

// simple symbolic states
#define SET   1
#define CLEAR 0

// prototypes
int createEventFlag(key_t key);
int setEventFlag(int semid);
int clearEventFlag(int semid);
int waitForEventFlag(int semid);
int getFlagState(int semid);

#endif

