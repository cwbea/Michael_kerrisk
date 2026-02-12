#ifndef EX1_POSIX_SHM_XFR_H
#define EX1_POSIX_SHM_XFR_H

#define _XOPEN_SOURCE 700

#include "tlpi_hdr.h"
#include <semaphore.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <sys/stat.h>

#define SHM_NAME "/shm_xfr"
#define SEM_WRITE_NAME "/sem_write"
#define SEM_READ_NAME "/sem_read"

#define BUF_SIZE 1024
#define OBJ_PERMS (S_IRUSR | S_IWUSR)

struct shmseg
{
	int cnt;
	char buf[BUF_SIZE];
};

sem_t *createSemaphore(const char *name, unsigned int value);
sem_t *openSemaphore(const char *name);
void waitSemaphore(sem_t *sem);
void postSemaphore(sem_t *sem);
void closeSemaphore(sem_t *sem);
void unlinkSemaphore(const char *name);

#endif


