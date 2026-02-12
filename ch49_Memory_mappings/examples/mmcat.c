#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	int fd;        //file descriptor
	struct stat sb; //to store file info

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s file\n", argv[0]);

	fd = open(argv[1], O_RDONLY);  //open file for reading 
	if (fd  == -1)
		errExit("open");

	//obtain size of file
	if (fstat(fd, &sb) == -1)  //fill 'sb' with info about the file
		errExit("fstat");

	//store file size in variable to use for memory mapping and write
	off_t fileSize = sb.st_size; 

	//map the file into memory
	char *addr; //pointer to mapped memory region
	
	addr = mmap(NULL, fileSize, PROT_READ, MAP_PRIVATE, fd, 0);
	if (addr == MAP_FAILED)
		errExit("mmap");

	//write the mapped memory to STDOUT
	if (write(STDOUT_FILENO, addr, fileSize) != fileSize)
		fatal("partial/failed write");

	//unmap memory, optional since program exits
	if (munmap(addr, fileSize) == -1)
		errExit("munmap");

	//close file descriptor
	if (close(fd) == -1)
		errExit("close");

	exit(EXIT_SUCCESS);
}
	 


