#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>

int main()
{
	int fd = open("data.bin", O_RDWR | O_CREAT, 0666);
	if (fd == -1)
	{
		perror("open");
		exit(1);
	}

	int page = getpagesize();
	printf("Page size: %d\n", page);

	//make the file large enough for 3 pages
	if (ftruncate(fd, 3 * page) == -1)
	{
		perror("ftruncate");
		exit(1);
	}

	printf("File extended to %d bytes\n", 3 * page);

	//reserve 3 pages of virtual memory
	void *base = mmap(NULL, 3 * page,
		       	PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);	

	if (base == MAP_FAILED)
	{
		perror("mmap reserve");
		exit(1);
	}

	printf("Reserved memory at %p\n", base);

	//MAP_FIXED overwrites the anonymous pages with file based pages
	//replace each of the 3 reserved pages with non-sequential parts of the file
	void *p0 = mmap(base + 0 * page, page, 
			PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0);

	void *p1 = mmap(base + 1 * page, page,
			PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 2 * page);

	void *p2 = mmap(base + 2 * page, page,
			PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 1 * page);

	if (p0 == MAP_FAILED || p1 == MAP_FAILED || p2 == MAP_FAILED)
	{
		perror("mmap nonlinear");
		exit(1);
	}

	printf("Nonlinear mapping created!\n");

	//read/write test to prove the mapping is nonlinear
	char *cbase = (char *)base;

	//write identifying characters
	cbase[0] = 'A';
	cbase[1 * page] = 'B';
	cbase[2 * page] = 'C';

	printf("Wrote A, B, C into nonlinear memory.\n");

	//clean up
	munmap(base, 3 * page);
	close(fd);

	exit(EXIT_SUCCESS);
}
	
	



