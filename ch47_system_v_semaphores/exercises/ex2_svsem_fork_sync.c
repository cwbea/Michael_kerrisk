#include "ex2_svsem_fork_sync.h"

int main()
{
	pid_t childPid;
	int semid = createSemaphore();

	switch (childPid = fork())
	{
		case -1:
			perror("fork");
			exit(EXIT_FAILURE);

		case 0:
			printf("[%s %ld] Child started - doing some work\n",
				currTime("%T"), (long) getpid());

			sleep(2); //simulate work

			printf("[%s %ld] Child about to signal parent\n",
				currTime("%T"), (long) getpid());

			//increment semaphore to signal parent
			struct sembuf sbChild = {0, 1, 0};
			if (semop(semid, &sbChild, 1) == -1)
			{
				perror("semop - child");
				_exit(EXIT_FAILURE);
			}

			_exit(EXIT_SUCCESS);

		default:
			printf("[%s %ld] Parent about to wait for child\n",
				currTime("%T"), (long)getpid());

			//prepare to decrement semaphore (wait)
			struct sembuf sbParent = {0, -1, 0};

			//wait until child increments the semaphore
			if (semop(semid, &sbParent, 1) == -1)
			{
				perror("semop - parent");
				exit(EXIT_FAILURE);
			}

			printf("[%s %ld] Parent detected child completion\n",
				currTime("%T"), (long)getpid());
	}

	//remove the semaphore
	if (semctl(semid, 0, IPC_RMID) == -1)
	{
		perror("semctl - remove");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}



