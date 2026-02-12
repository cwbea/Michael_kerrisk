/* size of file 1  = 2000000 bytes
 size of file 2  = 1000000 bytes
 With O_APPEND: the kernel guarantees that each write() call 
 appends atomically to the file. Even if two processes write
 simultaneously, the kernel ensures they don’t overwrite each other. 
 That’s why f1 ends up with the full 2,000,000 bytes.

Without O_APPEND (manual lseek): lseek() and write() are 
two separate system calls. Between them, another process can 
sneak in and write, so both processes may write at the same offset. 
This causes data loss, and the file size will be smaller than expected (f2 < 2,000,000). */






#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
	int fd;
	long numBytes;
	char *filename;
	char buf = 'a';
	int useLseek = 0;

	if (argc < 3 || argc > 4)
	{
		fprintf(stderr, "Usage: %s filename num-bytes [x]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	filename = argv[1];
	numBytes = atol(argv[2]);

	if (argc == 4)
		useLseek = 1;

	fd = open(filename, O_WRONLY | O_CREAT | (useLseek ? 0 : O_APPEND), 0644);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	for (long i = 0; i < numBytes; i++)
	{
		if (useLseek)
		{
			if (lseek(fd, 0, SEEK_END) == -1)
			{
				perror("lseek");
				exit(EXIT_FAILURE);
			}
		}
		
		if (write(fd, &buf, 1) != 1)
		{
			perror("write");
			exit(EXIT_FAILURE);
		}
	}

	close(fd);
	exit(EXIT_SUCCESS);
}

	


