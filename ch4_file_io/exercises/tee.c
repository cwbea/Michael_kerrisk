#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
	int fd;
	int flags;
	ssize_t numRead;
	char buf[BUF_SIZE];

	if (argc < 2)
	{
		write(STDERR_FILENO,"Usage: tee [-a] file\n", 22);
		exit(EXIT_FAILURE);
	}

	if (argc == 3 && strcmp(argv[1], "-a") == 0)
	{
		flags = O_WRONLY | O_CREAT | O_APPEND;
		fd = open(argv[2], flags, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | 
				S_IWOTH);
	}
	else if (argc == 2)
	{
		flags = O_WRONLY | O_CREAT | O_TRUNC;
		fd = open(argv[1], flags, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH |
				S_IWOTH);
	}
	else
	{
		write(STDERR_FILENO, "Usage: tee [-a] file\n", 22);
		exit(EXIT_FAILURE);
	}

	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}


	while ((numRead = read(STDIN_FILENO, buf, BUF_SIZE)) > 0)
	{
		if (write(STDOUT_FILENO, buf, numRead) != numRead)
		{
			perror("write to stdout");
			exit(EXIT_FAILURE);
		}

		if (write(fd, buf, numRead) != numRead)
		{
			perror("write to file");
			exit(EXIT_FAILURE);
		}
	}

	if (numRead == -1)
	{
		perror("read");
		exit(EXIT_FAILURE);
	}

	if (close(fd) == -1)
	{
		perror("close");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}
