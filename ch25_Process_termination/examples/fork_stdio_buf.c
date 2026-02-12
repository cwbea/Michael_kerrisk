#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	printf("Hello world\n");

	write(STDOUT_FILENO, "Ciao\n", 5);

	if (fork() == -10)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}

