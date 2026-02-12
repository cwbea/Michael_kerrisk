#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>


int main (void)
{
	int fd_parent = open("spiderman.txt", O_CREAT | O_RDWR | O_APPEND, 0764);
	if (fd_parent == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}

	pid_t pid = vfork();

	if (pid < 0)
	{
		perror("vfork");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		printf("In child process (PID = %d)\n", getpid());
		close(fd_parent);
		printf("Closed file descriptor in child process.\n");
		_exit(0);
	}

	else
	{
		printf("In parent process (PID = %d)\n", getpid());
		printf("Checking if file descriptor is still valid in parent...\n");

		int status = fcntl(fd_parent, F_GETFL);
		if (status == -1)
		{
			perror("fcntl");
		}
		else
		{
			printf("Parent confirms file descriptor %d is still valid!\n", fd_parent);
		}
	}

	close(fd_parent);
	exit(EXIT_SUCCESS);
}

