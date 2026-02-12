#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

int main()
{
	const char *filename = "tovald.txt";
	int fd;

	fd = open(filename, O_RDWR | O_CREAT | O_DSYNC | O_RSYNC, 0644);
	if (fd == -1)
	{
		perror("open");
		return 1;
	}

	const char *text = "Hello, O_DSYNC and O_RSYNC!\n";
	ssize_t bytes_written = write(fd, text, strlen(text));
	if (bytes_written == -1)
	{
		perror("write");
		close(fd);
		return 1;
	}

	lseek(fd, 0, SEEK_SET);

	char buffer[100];
	ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
	if (bytes_read == -1)
	{
		perror("read");
		close(fd);
		return -1;
	}

	buffer[bytes_read] = '\0';

	printf("Read from file: %s\n", buffer);

	close(fd);
	return 0;
}

