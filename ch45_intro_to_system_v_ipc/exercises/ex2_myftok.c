#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>


key_t my_ftok(const char *pathname, int proj_id)
{
	struct stat fileStat;

	if (stat(pathname, &fileStat) == -1)
	{
		perror("stat");
		exit(EXIT_FAILURE);
	}

	unsigned long inode = fileStat.st_ino;
	unsigned long dev = fileStat.st_dev;

	key_t key = (key_t)(((proj_id & 0xFF) << 24) | ((dev & 0xFF) << 16) |
			     (inode & 0xFFFF));

	return key;
}

int main()
{
	const char *file = "myftokfile.txt";
	int proj_id = 1;

	key_t key = my_ftok(file, proj_id);
	if (key == -1)
	{
		printf("Failed to generate key.\n");
		exit(EXIT_FAILURE);
	}

	printf("Generated key: %lx\n", (unsigned long)key);

	exit(EXIT_SUCCESS);
}



