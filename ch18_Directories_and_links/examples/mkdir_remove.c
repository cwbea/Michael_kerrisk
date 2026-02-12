#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

int main()
{
	const char *dirName = "testdir";

	if (mkdir(dirName, 0755) == -1)
	{
		perror("Failed to create directory");
		exit(EXIT_FAILURE);
	}

	printf("Directory '%s' created successfully.\n", dirName);

	if (remove(dirName) == -1)
	{
		perror("Failed to remove directory");
		exit(EXIT_FAILURE);
	}

	printf("Directory '%s' removed successfully.\n", dirName);

	return 0;
}
