#include "ex2_shm_xfr.h"
#include "tlpi_hdr.h"
#include <stdlib.h>

int main(void)
{
	int fd;
	struct shmseg *shmp;

	//open the mmap-backed up file
	//O_RDWR since we write to ready
	fd = open(SHM_FILE, O_RDWR);
	if (fd == -1)
		errExit("open");

	//map shared memory read-only
	shmp = mmap(NULL, sizeof(struct shmseg), 
		   PROT_READ | PROT_WRITE,  MAP_SHARED, fd, 0);

	if (shmp == MAP_FAILED)
		errExit("mmap");

	//read data from shared memory and write to stdout
	for (;;)
	{
		//wait until writer provides data
		while (shmp->ready == 0)
			;      //busy-wait

		if (shmp->cnt == 0)
		{
			shmp->ready = 0;
			break;
		}

		//write data to STDOUT
		if (write(STDOUT_FILENO, shmp->buf, shmp->cnt) != shmp->cnt)
			errExit("write");

		
		//mark data consumed
		shmp->ready = 0;
	}

	//cleanup
	if (munmap(shmp, sizeof(struct shmseg)) == -1)
		errExit("munmap");

	close(fd);

	exit(EXIT_SUCCESS);
}


