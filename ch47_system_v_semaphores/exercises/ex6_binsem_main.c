#include "ex6_binsem.h"
#include <stdio.h>
#include <unistd.h>

#define FIFO_PATH "/tmp/my_binsem"

int main(void)
{
	printf("Initializing semaphore...\n");
	if (binsem_init(FIFO_PATH, 1) == -1)
	{
		return 1;
	}

	printf("Trying to reserve semaphore...\n");
	if (binsem_reserve(FIFO_PATH) == 0)
	{
		printf("Semaphore reserved!\n");
	}

	printf("Trying non-blocking reserve (should fail)...\n");
	int res = binsem_tryreserve(FIFO_PATH);
	if (res == 1)
		printf("Semaphore busy, will try again later.\n");

	else if (res == 0)
		printf("Got it immediately.\n");

	else
		printf("Error.\n");

	printf("Releasing semaphore...\n");
	if (binsem_release(FIFO_PATH) == 0)
	{
		printf("Semaphore released!\n");
	}

	printf("Cleaning up semaphore...\n");
	binsem_destroy(FIFO_PATH);

	printf("Done.\n");
	return 0;
}

