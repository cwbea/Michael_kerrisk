#ifndef EX2_SHM_XFR_H
#define EX2_SHM_XFR_H

#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define SHM_FILE "/tmp/mmap_xfr"
#define BUF_SIZE 1024

struct shmseg
{
	int cnt;
	volatile int ready;       //1 = writer has new data, 0 = reader consumed
	char buf[BUF_SIZE];
};

#endif
