#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main()
{
	int dirfd = open("/tmp", O_RDONLY | O_DIRECTORY);
	if (dirfd == -1)
	{
		perror("open /tmp");
		return 1;
	}

	int fd = openat(dirfd, "myfile.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		perror("openat myfile.txt");
		close(dirfd);
		return 1;
	}

	const char *msg = "Hello from openat()!\n";
	if (write(fd, msg, strlen(msg)) == -1)
	{
		perror("write");
		close(fd);
		close(dirfd);
		return 1;
	}

	printf("File created successfully in /tmp/myfile.txt\n");

	close(fd);
	close(dirfd);

	return 0;
}
