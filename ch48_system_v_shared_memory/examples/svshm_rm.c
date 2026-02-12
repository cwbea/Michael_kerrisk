#include <sys/types.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "svshm.h"

static void usageErr(const char *format, const char *progName)
{
	fprintf(stderr, format, progName);
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	if (argc > 1 && strcmp(argv[1], "--help") == 0)
		usageErr("%s [shmid...]\n", argv[0]);

	//loop over all provided shmid arguments
	for (int j = 1; j < argc; j++)
	{
		int shmid = getInt(argv[j], 0, "shmid");
		if (shmctl(shmid, IPC_RMID, NULL) == -1)
			errExit("shmctl");
	}

	exit(EXIT_SUCCESS);
}
	
