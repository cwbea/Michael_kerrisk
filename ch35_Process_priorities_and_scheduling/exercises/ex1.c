#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[])
{
	if (argc < 3)
	{
		fprintf(stderr, "Usage: %s increment command [args...]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int increment = atoi(argv[1]);

	errno = 0;
	int new_nice = nice(increment);
	if (new_nice == -1 && errno != 0)
	{
		perror("nice");
		exit(EXIT_FAILURE);
	}

	execvp(argv[2], &argv[2]);

	perror("execvp");

	exit(EXIT_FAILURE);
}
