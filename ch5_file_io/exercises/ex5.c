#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main()
{
	int fd = open("grey.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

	if (fd == -1)
	{
		perror("open");
		return 1;
	}

	int fd_copy = dup(fd);

	if (fd_copy == -1)
	{
		perror("dup");
		return 1;
	}

	write(fd, "Unix", 5);
	write (fd_copy, " programming", 12);

	lseek(fd_copy, 0, SEEK_SET);

	write(fd, "start-", 6);

	fcntl(fd, F_SETFL, O_APPEND);

	int flags = fcntl(fd_copy, F_GETFL);

	if (flags == -1)
	{
		perror("fcntl");
		return 1;
	}

	if (flags & O_APPEND)
	{
		printf("O_APPEND flag is shared between fd and fd_copy\n");
	}
	else
	{
		printf("O_APPEND flag is NOT shared (unexpected)\n");
	}

	close(fd);
	close(fd_copy);

	return 0;
}



