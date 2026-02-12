#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

void sigsegv_handler(int sig)
{
	printf("Caught signal %d (SIGSEGV)\n", sig);
	_exit(EXIT_FAILURE);
}

int main()
{

	struct rlimit limit;

	limit.rlim_cur = 10 * 1024 * 1024; //soft limit 10MB
	limit.rlim_max = 50 * 1024 * 1024; //hard limit 50MB

	if (setrlimit(RLIMIT_AS, &limit) != 0)
	{
		perror("setrlimit failed");
		exit(EXIT_FAILURE);
	}

	printf("RLIMIT_AS soft limit set to %ld bytes\n", limit.rlim_cur);

	printf("Allocating 1MB blocks until limt is exceeded...\n");

	size_t block = 1024 * 1024;
	void *ptr;
	size_t count = 0;

	while (1)
	{
		ptr = malloc(block);
		if (ptr == NULL)
		{
			perror("malloc failed ENOMEM");
			printf("Total allocated blocks before failure: %zu MB\n", 
					count);
			break;
		}

		count++;
	}

	exit(EXIT_SUCCESS);
}

