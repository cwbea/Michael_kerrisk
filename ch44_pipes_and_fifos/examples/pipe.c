#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int main(void)
{
	int filedes[2];
	char buf[100];
	const char *msg = "Hello from parent\n";

	if (pipe(filedes) == -1)
		errExit("pipe");

	switch (fork())
	{
		case -1:
			errExit("fork");
			exit(EXIT_FAILURE);

		case 0:
			if (close(filedes[1]) == -1)
				errExit("close");
			ssize_t n = read(filedes[0], buf, sizeof(buf));
			if (n == 1)
				errExit("read");
			write(STDOUT_FILENO, buf, n);
			break;

		default:
			if (close(filedes[0]) == -1)
				errExit("close");
			if (write(filedes[1], msg, strlen(msg)) == -1)
				errExit("write");
			break;
	}

	exit(EXIT_SUCCESS);
}
	
