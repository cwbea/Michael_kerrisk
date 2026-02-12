#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 10

void usage(const char *progname)
{
	fprintf(stderr, "Usage: %s string\n", progname);
	exit(EXIT_FAILURE);
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void fatal(const char *msg)
{
	fprintf(stderr, "%s\n", msg);
	exit(EXIT_FAILURE);
}


int main(int argc, char *argv[])
{
	int pfd[2];
	char buf[BUF_SIZE];
	ssize_t numRead;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usage(argv[0]);

	if (pipe(pfd) == -1)
		errExit("pipe");

	switch (fork())
	{
		case -1:
			errExit("fork");
			exit(EXIT_FAILURE);

		case 0:
			if (close(pfd[1]) == -1)
				errExit("close - child");

			for (;;)
			{
				numRead = read(pfd[0], buf, BUF_SIZE);
				if (numRead == -1)
					errExit("read");
				if (numRead == 0)
					break;

				if (write(STDOUT_FILENO, buf, numRead) != numRead)
					fatal("child - partial/failed write");
			}

			write(STDOUT_FILENO, "\n", 1);
			if (close(pfd[0]) == -1)
				errExit("close");
			
			_exit(EXIT_SUCCESS);

		default:
			if (close(pfd[0]) == -1)
				errExit("close - parent");

			if (write(pfd[1], argv[1], strlen(argv[1])) != 
					(ssize_t)strlen(argv[1]))
			fatal("parent - partial/failed write");

			if (close(pfd[1]) == -1)
				errExit("close");

			wait(NULL);
			exit(EXIT_SUCCESS);
	}
}
				

				

