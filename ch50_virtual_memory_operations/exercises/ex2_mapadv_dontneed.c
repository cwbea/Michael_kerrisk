#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 4096   

int main()
{
	//open for file for demo
	int fd = open("/tmp/temfile", O_RDWR | O_CREAT, 0600);
	if (fd == -1)
	{
		perror("open");
		return 1;
	}

	//set the file size to match the mapping size
	if (ftruncate(fd, MAP_SIZE) == -1)
	{
		perror("ftruncate");
		return 1;
	}


	//create a writable, private memory mapping (with MAP_ANONYMOUS)
	void *addr = mmap(NULL, MAP_SIZE, PROT_READ | PROT_WRITE, 
			  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (addr == MAP_FAILED)
	{
		perror("mmap");
		return 1;
	}

	printf("Memory mapping created at address: %p\n", addr);
	
	//write data to the mapped memory
	char *mapped_memory = (char *) addr;
	for (int i = 0; i < MAP_SIZE; i++)
	{
		mapped_memory[i] = 'A' + (i % 26); //fill with letters A-Z
	}

	printf("Data written to the memory mapping.\n");

	//Advise the kernel that the memory is no longer needed
	if (madvise(addr, MAP_SIZE, MADV_DONTNEED)== -1)
	{
		perror("madvise");
		return 1;
	}

	printf("MADV_DONTNEED advice issued.\n");

	//check if data is still present
	for (int i = 0; i < MAP_SIZE; i++)
	{
		if (mapped_memory[i] != 'A' + (i % 26))
		{
			printf("Data at index %d is no longer valid.\n", i);
			break;
		}
	}

	printf("Verification complete.\n");
	
	//unmap the memory
	if (munmap(addr, MAP_SIZE) == -1)
	{
		perror("munmap");
		return 1;
	}

	printf("Memory unmapped.\n");

	//close the file
	close(fd);
	printf("File closed.\n");

	exit(EXIT_SUCCESS);
}
	

