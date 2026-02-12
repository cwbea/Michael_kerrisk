#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

void listFiles(const char *directoryPath)
{
	DIR *directoryPointer;
	struct dirent entryBuffer;
	struct dirent *resultEntry;
	int isCurrentDirectory;

	isCurrentDirectory = strcmp(directoryPath, ".") == 0;

	directoryPointer = opendir(directoryPath);

	if (directoryPointer == NULL)
	{
		perror("opendir failed");
		return;
	}

	for (;;)
	{
		errno = 0;

		if (readdir_r(directoryPointer, &entryBuffer, &resultEntry) != 0)
		{
			perror("readdir_r failed");
			break;
		}

		if (resultEntry ==  NULL)
		{
			break;
		}

		if (strcmp(entryBuffer.d_name, ".") == 0 || strcmp(entryBuffer.d_name, "..") == 0)
		{
			continue;
		}

		if (!isCurrentDirectory)
		{
			printf("%s/", directoryPath);
		}

		printf("%s\n", entryBuffer.d_name);
	}

	if (errno != 0)
	{
		perror("readdir_r error");
	}

	if (closedir(directoryPointer) == -1)
	{
		perror("Closedir failed");
	}
}


int main(int argc, char *argv[])
{
	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s [dir...]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	if (argc == 1)
	{
		listFiles(".");
	}
	else
	{
		for (argv++; *argv; argv++)
		{
			listFiles(*argv);
		}
	}

	exit(EXIT_SUCCESS);
}
