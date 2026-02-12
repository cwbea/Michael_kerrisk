#include <sys/types.h>
#include <sys/shm.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	struct shmid_ds ds;
	int shmid;

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s shmid\n", argv[0]);

	shmid = getInt(argv[1], 0, "shmid");

	//retrieve shared memory info
	if (shmctl(shmid, IPC_STAT, &ds) == -1)
		errExit("shmctl");

	printf("Shared memory segment ID: %d\n", shmid);
	printf("Owner UID: %d\n", ds.shm_perm.uid);
	printf("Owner GID: %d\n", ds.shm_perm.gid);
	printf("Creator PID: %d\n", ds.shm_cpid);
	printf("Last shmat() PID: %d\n", ds.shm_lpid);
	printf("Size: %zu bytes\n", ds.shm_segsz);
	printf("Last attach time: %s\n", ctime(&ds.shm_atime));
	printf("Last detach time: %s\n", ctime(&ds.shm_dtime));
	printf("Last change time: %s\n", ctime(&ds.shm_ctime));
	printf("Number of current attachments: %ld\n", (long) ds.shm_nattch);

	exit(EXIT_SUCCESS);
}
