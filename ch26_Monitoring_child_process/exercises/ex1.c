#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
	pid_t childPid;

	childPid = fork();

	if (childPid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (childPid == 0)
	{
		printf("Child [%d]: My parent PID is %d\n", getpid(), getppid());
		sleep(5);
		printf("Child [%d]: After parent exit, my parent PID is %d\n", getpid(), getppid());
		exit(EXIT_SUCCESS);
	}
	
	else
	{
		printf("Parent [%d]: I will exit now, leaving child [%d] oprhaned,\n",
				getpid(), childPid);

		sleep(2);

		printf("Parent [%d]: Now exiting.\n", getpid());
		
		exit(EXIT_SUCCESS);
	}
}










