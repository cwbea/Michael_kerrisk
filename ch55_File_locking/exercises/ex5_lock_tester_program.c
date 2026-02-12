#include "ex5_common.h"
#include <time.h>

int lock_byte(int, off_t, int);

int main(int argc, char *argv[])
{
	int fd;
	off_t byte_pos;
	int attempt;
	int n_value;
	int failures;

	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s <N_value>\n", argv[0]);
		fprintf(stderr, " N_value: position multipler (e.g 0, 10000, 20000, 30000, "
				 "40000)\n");
		fprintf(stderr, " Will attempt to lock byte (N_value * 2)\n");
		exit(EXIT_FAILURE);
	}

	n_value = atoi(argv[1]);
	byte_pos = n_value * 2;

	printf("Testing lock attempts on byte %ld (N=%d)\n", (long)byte_pos, n_value);
	printf("Will attempt %d lock operations...\n", NUM_ATTEMPTS);

	fd = open(TEST_FILE, O_RDWR);
	if (fd == -1)
	{
		fprintf(stderr, "Error opening file: %s\n", strerror(errno));
		fprintf(stderr, "Make sure program1 is running first!\n");
		exit(EXIT_FAILURE);
	}

	failures = 0;
	printf("Attempting %d lock operations...\n", NUM_ATTEMPTS);

	for (attempt = 0; attempt < NUM_ATTEMPTS; attempt++)
	{
		if (lock_byte(fd, byte_pos, F_SETLK) == -1)
		{
			failures++;
		}

		//progress indicator every 2000 attempts
		if ((attempt + 1) % 2000 == 0)
		{
			printf("  Completed %d attempts...\n", attempt + 1);
		}
	}

	printf("Completed %d lock attempts.\n", NUM_ATTEMPTS);
	printf("Failed attempts: %d (expected: %d)\n", failures, NUM_ATTEMPTS);
	
	close(fd);
	exit(EXIT_SUCCESS);
}

