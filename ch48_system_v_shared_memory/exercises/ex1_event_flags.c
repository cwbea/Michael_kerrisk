#include "ex1_event_flags.h"
#include <errno.h>
#include <string.h>
#include <unistd.h>

// create a semaphore initialized to 0 (cleared)
int createEventFlag(key_t key)
{
    int semid = semget(key, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("semget");
        exit(EXIT_FAILURE);
    }

    if (semctl(semid, 0, SETVAL, 0) == -1) {
        perror("semctl");
        exit(EXIT_FAILURE);
    }
    return semid;
}

// set (signal) the flag
int setEventFlag(int semid)
{
    struct sembuf op = {0, 1, 0};
    return semop(semid, &op, 1);
}

// clear (reset) the flag
int clearEventFlag(int semid)
{
    return semctl(semid, 0, SETVAL, 0);
}

// wait until flag is set (decrement)
int waitForEventFlag(int semid)
{
    struct sembuf op = {0, -1, 0};
    return semop(semid, &op, 1);
}

// return current flag state
int getFlagState(int semid)
{
    int val = semctl(semid, 0, GETVAL);
    if (val == -1) {
        perror("semctl");
        exit(EXIT_FAILURE);
    }
    return val > 0 ? SET : CLEAR;
}

