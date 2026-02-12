#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	int fd;
	size_t len;
	char *addr;

	//argv[0] = program name
	//argv[1] = shm obj name 
	//argv[2] = string data to write	
	if (argc != 3 || strcmp(argv[1], "--help") == 0)
	{
		usageErr("%s shm-name string\n", argv[0]);
	}

	printf("Will write to shared memory: %s\n", argv[1]);
	printf("Data to write: %s\n", argv[2]);

	//open shm obj
	//0 = no mode
	fd = shm_open(argv[1], O_RDWR, 0);
	if (fd == -1)
		errExit("shm_open");

	printf("Opened shared memory: %s\n", argv[1]);

	//calculate string length
	len = strlen(argv[2]);
	
	//resize shm to fit the string
	if (ftruncate(fd, len) == -1)
		errExit("ftruncate");

	printf("Resized to %ld bytes\n", (long) len);
	
	//Map shared memory into our address space
        // NULL = let kernel choose address
        // len = size to map
   	// PROT_READ | PROT_WRITE = we can read and write
    	// MAP_SHARED = changes are visible to other processes
   	// fd = file descriptor of shared memory
    	// 0 = offset (start from beginning)
	addr = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (addr == MAP_FAILED)
		errExit("mmap");

	//close fd (no longer needed after mmap)
	if (close(fd) == -1)
		errExit("close");

	//copy string data to shm
	printf("Copying %ld bytes\n", (long) len);
	memcpy(addr, argv[2], len);

	printf("Successfully wrote: %s\n", argv[2]);

	exit(EXIT_SUCCESS);
}


