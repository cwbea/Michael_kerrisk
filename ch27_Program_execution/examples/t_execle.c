#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	char *envVec[] = { "GREET=salut", "BYE=adieu", NULL };
	char *filename;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s pathname\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	filename = strrchr(argv[1], '/');

	if (filename != NULL)
		filename++;
	else
		filename = argv[1];

	execle(argv[1], filename, "hello world", (char *)NULL, envVec);

	perror("execle");
	exit(EXIT_FAILURE);
}
