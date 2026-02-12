#define _GNU_SOURCE
#include <sys/types.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "tlpi_hdr.h"

int main(void)
{
	int maxind, ind, shmid;
	struct shmid_ds ds;   //info for each shared memory segment
	struct shminfo shminfo;  //system - wide shared info

	//get size of the kernel 'shm_ids' array
	maxind = shmctl(0, SHM_INFO, (void *) &shminfo);
	if (maxind  == -1)
		errExit("shmctl-SHM_INFO");
	
	printf("Maximum index in kernel shm array: %d\n", maxind);

	//loop through each possible shared memory segment
	printf("%-5s %-8s %-10s %-12s %-9s\n", "Index", "ID", "Key", "Size", "#Attached\n");
	for (ind = 0; ind <= maxind; ind++)
	{
		shmid = shmctl(ind, SHM_STAT, &ds); //get info about segment at index ind
		if (shmid == -1)
		{
			//ignore invalid or inaccessible segments
			if (errno != EINVAL && errno != EACCES) 
				errMsg("shmctl-SHM_STAT");
			continue; //skip the invalid or inaccessible index
		}

		printf("%-5d %-8d 0x%08lx %-12ld %-9ld\n", ind, shmid, 
				               (unsigned long) ds.shm_perm.__key,
					       (long) ds.shm_segsz, (long) ds.shm_nattch);
	}

	exit(EXIT_SUCCESS);
}





