#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
	int fd;
	off_t off;

	if (argc != 3 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s pathname offset\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	fd = open(argv[1], O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	off = atoll(argv[2]);

	if (lseek(fd, off, SEEK_SET) == -1)
	{
		perror("lseek");
		close(fd);
		exit(EXIT_FAILURE);
	}

	if (write(fd, "test", 4) == -1)
	{
		perror("write");
		close(fd);
		exit(EXIT_FAILURE);
	}

	if (close(fd) == -1)
	{
		perror("close");
		exit(EXIT_FAILURE);
	}

	printf("Successfully wrote 4 bytes at offset %lld in file '%s'\n", (long long)off, argv[1]);

	return EXIT_SUCCESS;
}

