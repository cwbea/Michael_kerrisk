#define _GNU_SOURCE
#include <sys/shm.h>
#include "svshm.h"

int main(void)
{
	struct shm_info info;

	int max_id = shmctl(0, SHM_INFO, (struct shmid_ds *) &info);
	if (max_id == -1)
		errExit("shmctl");

	printf("Maximum ID index = %d\n", max_id);
	printf("shm_tot		= %ld\n", (long) info.shm_tot);
	printf("shm_rss		= %ld\n", (long) info.shm_rss);
	printf("shm_swp		= %ld\n", (long) info.shm_swp);
	printf("swap_attempts	= %ld\n", (long) info.swap_attempts);
	printf("swap_successes	= %ld\n", (long) info.swap_successes);

	exit(EXIT_SUCCESS);
}
