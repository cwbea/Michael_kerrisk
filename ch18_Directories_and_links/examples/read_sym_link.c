#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

int main()
{
	const char *targetFile = "realFile.txt";
	const char *linkFile = "mylink.ink";

	FILE *fp = fopen(targetFile, "w");
	if (fp == NULL)
	{
		perror("Failed to create target file");
		exit(EXIT_FAILURE);
	}

	fprintf(fp, "This is the real file.\n");
	fclose(fp);

	if (symlink(targetFile, linkFile) == -1)
	{
		perror("Failed to create symlink");
		exit(EXIT_FAILURE);
	}

	printf("Created symbolic link '%s' -> '%s'\n", linkFile, targetFile);

	char buffer[PATH_MAX];
	ssize_t len = readlink(linkFile, buffer, sizeof(buffer) - 1);

	if (len == -1)
	{
		perror("Failed to read symlink");
		exit(EXIT_FAILURE);
	}

	buffer[len] = '\0';

	printf("Symlink '%s' points to '%s'\n", linkFile, buffer);

	return 0;
}
