#include <semaphore.h>
#include <time.h>
#include <unistd.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	sem_t *sem;
	int timeout_secs;
	struct timespec ts;

	//check for progamme name + semaphore name + timeout
	if (argc < 3 || strcmp(argv[1], "--help") == 0)
		usageErr("%s sem-name timeout-secs\n", argv[0]);

	//convert the timeout argument (argv[2]) from string to integer
	timeout_secs = atoi(argv[2]);
	if (timeout_secs < 0)
		usageErr("timeout-secs must be >= 0\n");

	//open the existing named semaphore
	sem = sem_open(argv[1], 0);
	if (sem == SEM_FAILED)
		errExit("sem_open");

	//get the current time and store it in ts
	if (clock_gettime(CLOCK_REALTIME, &ts) == -1)
		errExit("clock_gettime");

	//add the relative timeout(secs) to the current time 
	//to create an absolute timeout time for sem_timedwait()
	ts.tv_sec += timeout_secs;

	//use sem_timedwait() instead of sem_wait() with our calculated timeout
	if (sem_timedwait(sem, &ts) == -1)
	{
		if (errno == ETIMEDOUT)
			printf("%ld sem_timedwait() timed out\n", (long) getpid());
		else
			errExit("sem_timedwait");
	}
	else
	{
		printf("%ld sem_timedwait() succeeded\n", (long) getpid());
	}

	exit(EXIT_SUCCESS);
}




