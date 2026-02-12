#include "ex1_posix_shm_xfr.h"

int main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;

	int fd, xfrs, bytes;
	struct shmseg *shmp;
	sem_t *semWrite, *semRead;

	semWrite = openSemaphore(SEM_WRITE_NAME);
	semRead = openSemaphore(SEM_READ_NAME);

	fd = shm_open(SHM_NAME, O_RDONLY, 0);
	if (fd == -1)
		errExit("shm_open");

	shmp = mmap(NULL, sizeof(struct shmseg), PROT_READ, MAP_SHARED, fd, 0);
	if (shmp == MAP_FAILED)
		errExit("mmap");

	close(fd);

	fprintf(stderr, "[READER] ready to receive data...\n");

	for (xfrs = 0, bytes = 0; ;xfrs++)
	{
		waitSemaphore(semRead);

		if (shmp->cnt == 0)
		{
			fprintf(stderr, "[READER] EOF received from writer\n");
			break;
		}

		bytes += shmp->cnt;

		fprintf(stderr, "[READER] Transfer #%d: %d bytes\n", xfrs + 1, shmp->cnt);
		fprintf(stderr, "[READER] content: ");
		write(STDERR_FILENO, shmp->buf, shmp->cnt);
		fprintf(stderr, "\n");

		if (write(STDOUT_FILENO, shmp->buf, shmp->cnt) != shmp->cnt)
			fatal("partial/failed write");

		postSemaphore(semWrite);
	}

	if (munmap(shmp, sizeof(struct shmseg)) == -1)
		errExit("munmap");

	postSemaphore(semWrite);

	closeSemaphore(semWrite);
	closeSemaphore(semRead);

	fprintf(stderr, "[READER] received %d bytes (%d xfrs)\n", bytes, xfrs);
	exit(EXIT_SUCCESS);
}

