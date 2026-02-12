#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/wait.h>


int main()
{
	pid_t child_pid;
	int status;

	child_pid = fork();

	if (child_pid == -1)
	{
		perror("fork failed");
		exit(EXIT_FAILURE);
	}

	if (child_pid == 0)
	{
		printf("Child: My PID is %d, my parent's PID is %d\n", getpid(), 
				getppid());

		sleep(3);

		execlp("sleep", "sleep", "5", NULL);

		perror("execlp failed in child");
		exit(EXIT_FAILURE);
	}

	else
	{
		printf("Parent: Created child with PID %d\n", child_pid);

		if (setpgid(child_pid, child_pid) == -1)
		{
			perror("Parent: setpgid before exec failed");
		}
		else
		{
			printf("Parent: successfully changed child's PGID before"
					 "exec\n");
		}

		//allow child to call exec
		sleep(5);

		//try changing child's pid after exec()
		if (setpgid(child_pid, child_pid) == -1)
		{
			perror("Parent: setpgid after exec failed");
		}
		else
		{
			printf("Parent: Unexpectedly changed child's PGID after"
					 "exec\n");
		}
		
		//wait for  child to finish so it doesn't become a zombie
		wait(&status);
		printf("Parent: Child exited with status %d\n", status);
	}

	return 0;
}




