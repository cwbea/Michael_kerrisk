#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int my_dup(int oldfd)
{
	return fcntl(oldfd, F_DUPFD, 0);
}

int my_dup2(int oldfd, int newfd)
{
	if (oldfd ==  newfd)
	{
		if (fcntl(oldfd, F_GETFL) == -1)
		{
			errno = EBADF;
			return -1;
		}
		return oldfd;
	}

	close(newfd);

	return fcntl(oldfd, F_DUPFD, newfd);
}

int main()
{
	int fd1, fd2, fd3;
	char buf[] = "Hello via my_dup/my_dup2!\n";

	fd1 = open("test.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd1  == -1)
	{
		perror("open");
		return 1;
	}

	fd2 = my_dup(fd1);
	if (fd2 == -1)
	{
		perror("my_dup");
		return 1;
	}
	
	fd3 = my_dup2(fd1, fd2 + 5);
	if (fd3 == -1)
	{
		perror("my_dup2");
		return 1;
	}

	if (write(fd2, buf, sizeof(buf) - 1) == -1)
	{
		perror("write fd2");
	}

	if (write(fd3, buf, sizeof(buf) - 1) == -1)
	{
		perror("write fd3");
	}

	close(fd1);
	close(fd2);
	close(fd3);

	return 0;
}

