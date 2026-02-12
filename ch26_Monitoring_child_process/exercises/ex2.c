#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
	pid_t parent, child;

	printf("Grandparent (PID %d) starting...\n", getpid());

	parent = fork();
	if (parent == 0)
	{
		printf("Parent (PID %d, PPID %d) starting...\n", getpid(), getppid());

		child = fork();
		if (child == 0)
		{
			printf("Child (PID %d, PPID %d) starting...\n", getpid(), getppid());
			sleep(3);
			printf("Child (PID %d) now sees PPID = %d\n", getpid(), getppid());
			exit(0);
		}

		printf("Parent (PID %d) exiting now...\n", getpid());
		exit(0);
	}

	printf("Grandparent (PID %d): sleeping while child runs...\n", getpid());
	sleep(10);

	int status;
	waitpid(parent, &status, 0);
	printf("Grandparent (PID %d): waited for parent, parent reaped.\n", getpid());

	//reap the grandchild also
	wait(NULL);

	return 0;
}
