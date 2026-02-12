#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>

int get_positive_int(const char *str)
{
	char *endptr;
	
	long val = strtol(str, &endptr, 10);

	if (*endptr != '\0' || val <= 0)
	{
		fprintf(stderr, "Invalid positive number: %s\n", str);
		exit(EXIT_FAILURE);
	}

	return (int) val;
}

void usage_exit(const char *prog_name)
{
	fprintf(stderr, "Usage: %s [num-children]\n", prog_name);
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	int numChildren;
	int childIndex;
	pid_t childPid;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	{
		usage_exit(argv[0]);
	}

	numChildren = (argc > 1) ? get_positive_int(argv[1]) : 1;

	setbuf(stdout, NULL);

	for (childIndex = 0; childIndex < numChildren; childIndex++)
	{
		childPid = fork();

		switch (childPid)
		{
			case -1:
				perror("fork error");
				exit(EXIT_FAILURE);
				break;

			case 0:
				printf("%d child\n", childIndex);
				_exit(EXIT_SUCCESS);

			default:
				printf("%d parent\n", childIndex);

				if (wait(NULL) == -1)
				{
					perror("wait error");
					exit(EXIT_FAILURE);
				}

				break;
		}
	}

	exit(EXIT_SUCCESS);
}



