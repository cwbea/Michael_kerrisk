#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	int fd;
	char *addr;
	struct stat sb;		//structure to hold file/object stats

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s shm-name\n", argv[0]);

	//open existing shm obj in read-only mode
	fd = shm_open(argv[1], O_RDONLY, 0);
	if (fd == -1)
		errExit("shm_open");

	//get the size of the shm obj
	if (fstat(fd, &sb) == -1)
		errExit("fstat");

	//map the shm into our addr space
	addr = mmap(NULL, sb.st_size, PROT_READ, MAP_SHARED, fd, 0);
	if (addr == MAP_FAILED)
		errExit("mmap");

	//close fd, no longer needed
	if (close(fd) == -1)
		errExit("close");

	//write shm content to standard output
	write(STDOUT_FILENO, addr, sb.st_size);

	//print a newline for clean output formatting
	printf("\n");

	exit(EXIT_SUCCESS);
}


