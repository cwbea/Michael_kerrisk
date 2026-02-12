#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <limits.h>

int main()
{
	char buffer[PATH_MAX];

	if (getcwd(buffer, sizeof(buffer)) != NULL)
	{
		printf("starting directory: %s\n", buffer);
	}
	else
	{
		perror("getcwd error");
		return 1;
	}

	int fd = open("/tmp", O_RDONLY | O_DIRECTORY);
	if (fd == -1)
	{
		perror("open error");
		return 1;
	}

	if (fchdir(fd) == 0)
	{
		printf("Changed directory to /tmp using fchdir successfully.\n");
	}
	else
	{
		perror("fchdir error");
		close(fd);
		return 1;
	}

	if (getcwd(buffer, sizeof(buffer)) != NULL)
	{
		printf("New directory: %s\n", buffer);
	}
	else
	{
		perror("getcwd error");
		close(fd);
		return 1;
	}

	close(fd);
	return 0;
}
