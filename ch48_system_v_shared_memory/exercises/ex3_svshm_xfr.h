#ifndef EX3_SVSHM_XFR_H
#define EX3_SVSHM_XFR_H

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sem.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "binary_sems.h"


#define SHM_KEY 0x1234
#define SEM_KEY 0x5678

//perms for IPC objects
#define OBJ_PERMS (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)

//semaphore numbers
#define WRITE_SEM 0 //writer access index
#define READ_SEM 1  //reader access index

//Buffer size for transfer (can override with -D option in compilation)
#ifndef BUF_SIZE
#define BUF_SIZE 4096
#endif

//shared memory segment structure
struct shmseg
{
	int cnt;           //no of bytes used in buf
	char buf[BUF_SIZE]; //data being transferred
};

#endif

