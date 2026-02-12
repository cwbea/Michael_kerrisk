#include "ex2_shm_xfr.h"
#include "tlpi_hdr.h"
#include <stdlib.h>

int main(void)
{
	int fd;
	struct shmseg *shmp;

	//create or open mmap backed up file
	fd = open(SHM_FILE, O_RDWR | O_CREAT, 0600);
	if (fd == -1)
		errExit("open");

	//ensure file is large enough for struct
	if (ftruncate(fd, sizeof(struct shmseg)) == -1)
		errExit("ftruncate");

	//map memory
	shmp = mmap(NULL, sizeof(struct shmseg),
		    PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

	if (shmp == MAP_FAILED)
		errExit("mmap");

	//file descriptor no longer needed once mapped
	close(fd);

	//write data from stdin into the mapped region
	for (;;)
	{
		//wait until reader has consumed previous data
		while (shmp->ready == 1)
			;  //busy-wait


		shmp->cnt = read(STDIN_FILENO, shmp->buf, BUF_SIZE);
		if (shmp->cnt == -1)
			errExit("read");

		//mark new data ready for reader
		shmp->ready = 1;  

		if (shmp->cnt == 0)
			break;
	}

	//cleanup
	if (munmap(shmp, sizeof(struct shmseg)) == -1)
		errExit("munmap");
	

	exit(EXIT_SUCCESS);
}



