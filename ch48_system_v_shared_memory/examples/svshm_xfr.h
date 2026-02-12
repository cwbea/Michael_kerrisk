#ifndef SVSHM_XFR_H
#define SVSHM_XFR_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>


#define SHM_KEY 0x1234

#define SEM_KEY 0x5678

#define OBJ_PERMS (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)

#define WRITE_SEM 0
#define READ_SEM 1

#ifndef BUF_SIZE
#define BUF_SIZE 1024
#endif


struct shmseg
{
	int cnt; //no of bytes used in buffer
	char buf[BUF_SIZE]; //data buffer
};

#endif

