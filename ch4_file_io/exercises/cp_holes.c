#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s source_file target_file\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int inputFd = open(argv[1], O_RDONLY);
	if (inputFd == -1)
	{
		perror("open source");
		exit(EXIT_FAILURE);
	}

	int outputFd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP |
			S_IROTH);

	if (outputFd == -1)
	{
		perror("open target");
		close(inputFd);
		exit(EXIT_FAILURE);
	}

	char buf[4096];
	ssize_t numRead;

	while ((numRead = read(inputFd, buf, sizeof(buf))) > 0)
	{
		for (ssize_t i = 0; i < numRead; i++)
		{
			if (buf[i] == '\0')
			{
				if (lseek(outputFd, 1, SEEK_CUR) == -1)
				{
					perror("lseek");
					close(inputFd);
					close(outputFd);
					exit(EXIT_FAILURE);
				}
			}
			else
			{
				if (write(outputFd, &buf[i], 1) != 1)
				{
					perror("write");
					close(inputFd);
					close(outputFd);
					exit(EXIT_FAILURE);
				}
			}
		}
	}

	if (numRead == -1)
	{
		perror("read");
		close(inputFd);
		close(outputFd);
		exit(EXIT_FAILURE);
	}

	if (close(inputFd) == -1)
	{
		perror("close input");
		exit(EXIT_FAILURE);
	}

	if (close(outputFd) == -1)
	{
		perror("close output");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}

