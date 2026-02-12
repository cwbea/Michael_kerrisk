#include <stdio.h>
#include <unistd.h>
#include <sys/time.h>
#include <fcntl.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		printf("Usage: %s <filename>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	struct timeval times[2];

	gettimeofday(&times[0], NULL);

	gettimeofday(&times[1], NULL);
	times[1].tv_sec += 10;

	if (utimes(argv[1], times) == -1)
	{
		perror("utimes");
		exit(EXIT_FAILURE);
	}

	printf("Timestamps updated for file: %s\n", argv[1]);

	return 0;
}
