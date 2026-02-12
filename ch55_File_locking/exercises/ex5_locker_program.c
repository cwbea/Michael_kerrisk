#include "ex5_common.h"

int lock_byte(int, off_t, int);

int main(void)
{
	int fd;
	off_t byte_pos;
	int lock_count;

	fd = open(TEST_FILE, O_RDWR | O_CREAT, 0666);
	if (fd == -1)
	{
		fprintf(stderr, "Error opeing file: %s\n", strerror(errno));
		exit(EXIT_FAILURE);
	}

	printf("Acquiring %d locks on alternating bytes...\n", NUM_LOCKS);

	for (lock_count = 0; lock_count < NUM_LOCKS; lock_count++)
	{
		byte_pos = lock_count * 2;

		if (lock_byte(fd, byte_pos, F_SETLKW) == -1)
		{
			fprintf(stderr, "Failed to lock byte %ld: %s\n", (long)byte_pos,
				strerror(errno));
			exit(EXIT_FAILURE);
		}

		//progress indicator
		if ((lock_count + 1) % 5000 == 0)
		{
			printf("  Acquired %d locks...\n", lock_count + 1);
		}
	}

	printf("Successfully acquired all %d locks.\n", NUM_LOCKS);
	printf("Program is now sleeping. Press ctrl+c to terminate.\n");

	pause();

	close(fd);
	exit(EXIT_SUCCESS);
}
