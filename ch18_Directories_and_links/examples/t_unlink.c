#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define CMD_SIZE 200
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
	int fileDescriptor;
	int blockIndex;
	int numBlocks;
	char shellCommand[CMD_SIZE];
	char buffer[BUF_SIZE];

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s temp-ile [num-1kB-blocks]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	numBlocks = (argc > 2) ? atoi(argv[2]) : 100000;

	fileDescriptor = open(argv[1], O_WRONLY | O_CREAT | O_EXCL, S_IRUSR | S_IWUSR);

	if (fileDescriptor == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	if (unlink(argv[1]) == -1)
	{
		perror("unlink");
		exit(EXIT_FAILURE);
	}

	for (blockIndex = 0; blockIndex < numBlocks; blockIndex++)
	{
		if (write(fileDescriptor, buffer, BUF_SIZE) != BUF_SIZE)
		{
			fprintf(stderr, "partial/failed write\n");
			exit(EXIT_FAILURE);
		}
	}

	snprintf(shellCommand, CMD_SIZE, "df -k `dirname %s`", argv[1]);

	system(shellCommand);

	if (close(fileDescriptor) == -1)
	{
		perror("close");
		exit(EXIT_FAILURE);
	}

	printf("********** Closed file Descriptor\n");

	system(shellCommand);

	exit(EXIT_SUCCESS);
}

	

