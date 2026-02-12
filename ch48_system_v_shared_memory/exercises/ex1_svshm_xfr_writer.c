#include <sys/types.h>
#include <sys/shm.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "ex1_event_flags.h"

#define SHM_KEY         0x1234
#define WRITE_FLAG_KEY  0x5678
#define READ_FLAG_KEY   0x6789
#define BUF_SIZE        1024

struct shmseg {
    int  cnt;
    char buf[BUF_SIZE];
};

int main(void)
{
    int shmid, writeFlag, readFlag, xfrs = 0, bytes = 0;
    struct shmseg *shmp;

    // create shared memory
    shmid = shmget(SHM_KEY, sizeof(struct shmseg), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // attach shared memory
    shmp = shmat(shmid, NULL, 0);
    if (shmp == (void *) -1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // create event flags
    writeFlag = createEventFlag(WRITE_FLAG_KEY);
    readFlag  = createEventFlag(READ_FLAG_KEY);

    // writer starts allowed to write first
    if (setEventFlag(writeFlag) == -1) {
        perror("setEventFlag");
        exit(EXIT_FAILURE);
    }

    // main transfer loop
    while (1) {
        // wait for permission to write
        if (waitForEventFlag(writeFlag) == -1) {
            perror("waitForEventFlag");
            exit(EXIT_FAILURE);
        }

        shmp->cnt = read(STDIN_FILENO, shmp->buf, BUF_SIZE);
        if (shmp->cnt == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        if (setEventFlag(readFlag) == -1) {
            perror("setEventFlag");
            exit(EXIT_FAILURE);
        }

        xfrs++;
        bytes += shmp->cnt;

        if (shmp->cnt == 0)   // EOF reached
            break;
    }

    // detach but do NOT remove yet (reader still needs it)
    if (shmdt(shmp) == -1)
        perror("shmdt");

    printf("Sent %d bytes (%d xfrs)\n", bytes, xfrs);
    return 0;
}

