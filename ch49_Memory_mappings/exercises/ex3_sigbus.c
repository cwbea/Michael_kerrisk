#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>

void sigbus_handler(int sig)
{
	(void) sig;

	const char *message = "Caught SIGBUS - memory access error "
		               "(probably out-of-bounds write).\n";

	write(STDOUT_FILENO, message, strlen(message));

	exit(EXIT_FAILURE);
}

int main(void)
{
	//set signal handler for SIGBUS
	signal(SIGBUS, sigbus_handler);
	
	//setup for SIGBUS: map more memory than the file can support
	int fd = open("testfile.bin", O_RDWR | O_CREAT, 0666);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	//make the file small size (1KB)
	if (ftruncate(fd, 1024) == -1)
	{
		perror("ftruncate");
		exit(EXIT_FAILURE);
	}

	//map 4kB
	size_t map_size = 4096;
	char *addr = mmap(NULL, map_size, PROT_READ | PROT_WRITE,
		          MAP_PRIVATE, fd, 0);	  
     
	if (addr == MAP_FAILED)
	{
		perror("mmap");
		exit(EXIT_FAILURE);
	}

	printf("Mapped 4KB, but the file is only 1KB.\n");

	/*
	char *aligned_addr = (char *)(((uintptr_t)(addr + 1024) +
			     (getpagesize() - 1)) & ~(getpagesize() - 1));

	//change memory protection to trigger SIGBUS when accessed
	if (mprotect(aligned_addr, map_size - (aligned_addr - addr),
		     PROT_NONE) == -1)
	{
		perror("mprotect");
		exit(EXIT_FAILURE);
	} */

	//Attempt to write past the end of the file (this should trigger SIGBUS)
	addr[2000] = 'X'; 
	
	//unmap and clean up (this won't be reached due to SIGBUS)
	if (munmap(addr, map_size) == -1)
	{
		perror("munmap");
		exit(EXIT_FAILURE);
	}

	if (close(fd) == -1)
	{
		perror("close");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}



