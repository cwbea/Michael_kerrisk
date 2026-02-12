#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
	char filename[] = "tempfileXXXXXX";

	int fd = mkstemp(filename);
	if (fd == -1)
	{
		perror("mkstemp failed");
		return 1;
	}

	printf("Temporary file created: %s\n", filename);

	write(fd, "Hello, Linux!\n", 14);

	close(fd);

	unlink(filename);

	return 0;
}
