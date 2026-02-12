#include "ex1_posix_shm_xfr.h"

int main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;

	int fd, bytes, xfrs;
	struct shmseg *shmp;
	sem_t *semWrite, *semRead;

	semWrite = createSemaphore(SEM_WRITE_NAME, 1);
	semRead = createSemaphore(SEM_READ_NAME, 0);

	fd = shm_open(SHM_NAME, O_CREAT | O_EXCL | O_RDWR, OBJ_PERMS);
	if (fd == -1)
		errExit("shm_open");

	if (ftruncate(fd, sizeof(struct shmseg)) == -1)
		errExit("ftruncate");

	shmp = mmap(NULL, sizeof(struct shmseg), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (shmp == MAP_FAILED)
		errExit("mmap");

	close(fd);

	for (xfrs = 0, bytes = 0; ;xfrs++, bytes += shmp->cnt)
	{
		waitSemaphore(semWrite);

		shmp->cnt = read(STDIN_FILENO, shmp->buf, BUF_SIZE);
		if (shmp->cnt == -1)
			errExit("read");

		postSemaphore(semRead);

		if (shmp->cnt == 0)
			break;
	}

	waitSemaphore(semWrite);

	if (munmap(shmp, sizeof(struct shmseg)) == -1)
		errExit("munmap");

	if (shm_unlink(SHM_NAME) == -1)
		errExit("shm_unlink");

	 closeSemaphore(semWrite);
	 closeSemaphore(semRead);
	 unlinkSemaphore(SEM_WRITE_NAME);
	 unlinkSemaphore(SEM_READ_NAME);

	 fprintf(stderr, "[WRITER] Sent %d bytes (%d xfrs)\n", bytes, xfrs);
	 exit(EXIT_SUCCESS);
}

		
