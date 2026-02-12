#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <errno.h>

void listFiles(const char *directoryPath)
{
	DIR *directoryPointer;
	struct dirent *directoryEntry;
	int isCurrentDirectory;

	isCurrentDirectory = strcmp(directoryPath, ".") == 0;

	directoryPointer = opendir(directoryPath);

	if (directoryPointer == NULL)
	{
		perror("Failed to open directory");
		return;
	}

	for (;;)
	{
		errno = 0;

		directoryEntry = readdir(directoryPointer);

		if (directoryEntry == NULL)
			break;

		if (strcmp(directoryEntry->d_name, ".") == 0 ||
				strcmp(directoryEntry->d_name, "..") == 0)
			continue;

		if (!isCurrentDirectory)
			printf("%s/", directoryPath);

		printf("%s\n", directoryEntry->d_name);
	}

	if (errno != 0)
	{
		perror("Error reading directory");
	}

	if (closedir(directoryPointer) == -1)
	{
		perror("Failed to close directory");
	}

}


int main(int argc, char *argv[])
{
	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	{
		printf("Usage: %s [dir...]\n", argv[0]);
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
