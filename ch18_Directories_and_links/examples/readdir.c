#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>

int main(int argc, char *argv[])
{
	DIR *directoryPointer;
	struct dirent *directoryEntry;

	if (argc < 2)
	{
		printf("Usage: %s <directory>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	directoryPointer = opendir(argv[1]);
	if (directoryPointer == NULL)
	{
		perror("Failed to open directory");
		exit(EXIT_FAILURE);
	}

	while ((directoryEntry = readdir(directoryPointer)) != NULL)
	{
		if (strcmp(directoryEntry->d_name, ".") == 0 ||
				strcmp(directoryEntry->d_name, "..") == 0)
		{
			continue;
		}

		printf("%s\n", directoryEntry->d_name);
	}

	if (closedir(directoryPointer) == -1)
	{
		perror("Failed to close directory");
		exit(EXIT_FAILURE);
	}

	return 0;
}

