#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

int main()
{
	const char *filename = "example.txt";
	char buf[100];
	ssize_t cnt;

	int fd = open(filename, O_RDONLY);
	if (fd == -1)
	{
		perror("Failed to open file");
		return EXIT_FAILURE;
	}

	cnt = read(fd, buf, sizeof(buf));
	if (cnt == -1)
	{
		if (errno == EINTR)
		{
			fprintf(stderr, "read was interrupted by a signal\n");
		}
		else
		{
			fprintf(stderr, "read failed: %s\n", strerror(errno));
		}
	}
	else
	{
		printf("Read %zd bytes:\n", cnt);
		fwrite(buf, 1, cnt, stdout);
		printf("\n");
	}

	close(fd);
	return EXIT_SUCCESS;
}
