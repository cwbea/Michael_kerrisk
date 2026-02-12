#include <sys/types.h>
#include <sys/shm.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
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

    // wait until writer creates shared memory
    while ((shmid = shmget(SHM_KEY, sizeof(struct shmseg), 0)) == -1) {
        if (errno == ENOENT) {
            sleep(1);
            continue;
        } else {
            perror("shmget");
            exit(EXIT_FAILURE);
        }
    }

    // attach shared memory
    shmp = shmat(shmid, NULL, 0);
    if (shmp == (void *) -1) {
        perror("shmat");
        exit(EXIT_FAILURE);
    }

    // get existing semaphores
    writeFlag = semget(WRITE_FLAG_KEY, 1, 0);
    if (writeFlag == -1) {
        perror("semget writeFlag");
        exit(EXIT_FAILURE);
    }

    readFlag = semget(READ_FLAG_KEY, 1, 0);
    if (readFlag == -1) {
        perror("semget readFlag");
        exit(EXIT_FAILURE);
    }

    // main receive loop
    while (1) {
        if (waitForEventFlag(readFlag) == -1) {
            perror("waitForEventFlag");
            exit(EXIT_FAILURE);
        }

        if (shmp->cnt == 0)
            break;

        if (write(STDOUT_FILENO, shmp->buf, shmp->cnt) != shmp->cnt) {
            perror("write");
            exit(EXIT_FAILURE);
        }

        if (setEventFlag(writeFlag) == -1) {
            perror("setEventFlag");
            exit(EXIT_FAILURE);
        }

        xfrs++;
        bytes += shmp->cnt;
    }

    if (shmdt(shmp) == -1)
        perror("shmdt");

    // safe to remove shared memory now
    if (shmctl(shmid, IPC_RMID, NULL) == -1)
        perror("shmctl IPC_RMID");

    printf("Received %d bytes (%d xfrs)\n", bytes, xfrs);
    return 0;
}

