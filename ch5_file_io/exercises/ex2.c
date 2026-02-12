/* The data appears at the end of the file. 
O_APPEND tells the kernel:
Always append writes at the end of the file, 
no matter what the current file offset is.”

Even though we did lseek(fd, 0, SEEK_SET) 
to move the file offset to the beginning,
when write() is called, the kernel ignores that offset
and instead moves the offset to the end of the file before writing.

So the data always goes to the end of the file. */




#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
	int fd;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s <filename>", argv[0]);
		exit(EXIT_FAILURE);
	}

	fd = open(argv[1], O_WRONLY | O_APPEND);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	if (lseek(fd, 0, SEEK_SET) == -1)
	{
		perror("lseek");
		close(fd);
		exit(EXIT_FAILURE);
	}

	if (write(fd, "Hello\n", 6) == -1)
	{
		perror("write");
		close(fd);
		exit(EXIT_FAILURE);
	}

	close(fd);
	return 0;
}
