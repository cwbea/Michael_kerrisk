#ifdef USE_MAP_ANON
#define _BSD_SOURCE
#endif
#include <sys/mman.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "tlpi_hdr.h"

int main()
{
	int *addr;
#ifdef USE_MAP_ANON
	//map an anonymous shared memory region for one int
	addr = mmap(NULL, sizeof(int), 
		   PROT_READ | PROT_WRITE, 
		   MAP_SHARED | MAP_ANONYMOUS,
		   -1, 0);

	if (addr == MAP_FAILED)
		errExit("mmap");
#else
	int fd;

	//open /dev/zero so we can map a zero filled shared page
	fd = open("/dev/zero", O_RDWR);
	if (fd == -1)
		errExit("open");

	addr = mmap(NULL, sizeof(int), 
		    PROT_READ | PROT_WRITE,
		    MAP_SHARED, fd, 0);

	if (addr == MAP_FAILED)
		errExit("mmap");

	if (close(fd) == -1)
		errExit("close");
#endif

	*addr = 1;

	switch (fork())
	{
		case -1:
			errExit("fork");
			exit(EXIT_FAILURE);

		case 0:
			printf("Child started, value = %d\n", *addr);
			(*addr)++;
			if (munmap(addr, sizeof(int)) == -1)
				errExit("munmap");
			_exit(EXIT_SUCCESS);

		default:
			//parent process
			if (wait(NULL) == -1)      //wait for child to finish
				errExit("wait");

			printf("In parent, value = %d\n", *addr);

			if (munmap(addr, sizeof(int)) == -1)
				errExit("munmap");

			exit(EXIT_SUCCESS);
	}
}
	
		

