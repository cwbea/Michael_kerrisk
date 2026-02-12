#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
	int flags;

	if (argc > 1)
	{
		flags = fcntl(STDOUT_FILENO, F_GETFD);

		if (flags == -1)
		{
			perror("fcntl - F_GETFD");
			exit(EXIT_FAILURE);
		}

		flags |= FD_CLOEXEC;

		if (fcntl(STDOUT_FILENO, F_SETFD, flags) == -1)
		{
			perror("fcntl - F_SETFD");
			exit(EXIT_FAILURE);
		}
	}

	execlp("ls", "ls", "-l", argv[0], (char *) NULL);

	perror("execlp");
	exit(EXIT_FAILURE);
}
