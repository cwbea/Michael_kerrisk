#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <unistd.h>

int main()
{
	struct rlimit rl;
	size_t lock_size = 10 *1024 * 1024; //10MB
	void *mem;

	//set RLIMIT_MEMLOCK to a lower value (e.g., 4MB) for testing
	rl.rlim_cur = 4 * 1024 * 1024;  //current soft limit 4MB
	rl.rlim_max = 4 * 1024 * 1024;  //max limit 4MB
	
	//set the resource limt for RLIMIT_MEMLOCK
	if (setrlimit(RLIMIT_MEMLOCK, &rl) != 0)
	{
		perror("Failed to set resource limit");
		exit(1);
	}

	//display the current RLIMIT_MEMLOCK limit
	if (getrlimit(RLIMIT_MEMLOCK, &rl) == 0)
	{
		printf("Current RLIMIT_MEMLOCK limit: soft = %lu bytes, hard = %lu bytes\n",
				                            rl.rlim_cur, rl.rlim_max);
	}
	else
	{
		perror("Failed to get RLIMIT_MEMLOCK");
		exit(1);
	}

	//allocate memory and try to lock more than the limit
	mem = malloc(lock_size);

	if (mlock(mem, lock_size) == -1)
	{
		perror("mlock failed");
	}
	else
	{
		printf("Memory locked successfully!\n");
	}

	//clean up
	free(mem);
	printf("Program completed.\n");

	exit(EXIT_SUCCESS);
}
