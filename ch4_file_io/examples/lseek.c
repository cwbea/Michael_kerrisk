#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
	int fd;
	char *text1 = "Hello";
	char *text2 = "Linux";

	fd = open("lseek_demo.txt", O_RDWR | O_CREAT | O_TRUNC, S_IRUSR |S_IWUSR);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	if (write(fd, text1, strlen(text1)) == -1)
	{
		perror("write");
		close(fd);
		exit(EXIT_FAILURE);
	}

	if (lseek(fd, 10, SEEK_CUR) == -1)
	{
		perror("lseek");
		close(fd);
		exit(EXIT_FAILURE);
	}

	if (write(fd, text2, strlen(text2)) == -1)
	{
		perror("write");
		close(fd);
		exit(EXIT_FAILURE);
	}

	close(fd);

	return 0;
}
