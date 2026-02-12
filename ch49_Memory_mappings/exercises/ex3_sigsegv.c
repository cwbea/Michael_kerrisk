#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>

void sigsegv_handler(int sig)
{
	(void) sig;
	printf("Caught SIGSEGV -illegal memory access (segmentation fault).\n");
	exit(EXIT_FAILURE);
}

int main(void)
{
	//set signal handler for SIGSEGV
	signal(SIGSEGV, sigsegv_handler);

	size_t map_size = 4096;

	//map an anonymous memory region (no file backing)
	char *addr = mmap(NULL, map_size, PROT_READ | PROT_WRITE,
			  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	
	if (addr == MAP_FAILED)
	{
		perror("mmap");
		exit(EXIT_FAILURE);
	}

	printf("Mapped anonymous memory (4 KB).\n");

	//unmap the second half of the region (2 KB)
	munmap(addr + 2048, 2048);

	printf("Unmapped the last 2 KB.Accessing this part will trigger SIGSEGV.\n");	
	//Access the unmapped memory region (this should trigger SIGSEGV)
	addr[3000] = 'Z';

	//clean up remaining mapping
	munmap(addr, 2048);

	exit(EXIT_SUCCESS);
}

