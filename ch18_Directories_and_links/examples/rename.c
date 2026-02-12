#include <stdio.h>
#include <stdlib.h>

int main()
{
	const char *oldFileName = "oldfile.txt";
	const char *newFileName = "newfile.txt";

	FILE *fp = fopen(oldFileName, "w");
	if (fp == NULL)
	{
		perror("Failed to create file");
		exit(EXIT_FAILURE);
	}

	fprintf(fp, "This is a test file.\n");
	fclose(fp);

	if (rename(oldFileName, newFileName) != 0)
	{
		perror("Error renaming file");
		exit(EXIT_FAILURE);
	}

	printf("File renamed successfully from %s to %s\n", oldFileName, newFileName);

	return 0;
}
