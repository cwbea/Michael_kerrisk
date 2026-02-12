#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int func(int arg)
{
	return arg * 2;
}

int main(void)
{
	pid_t childPid;
	int status;
	
	childPid = fork();
	if (childPid == -1)
	{
		perror("fork error");
		exit(EXIT_FAILURE);
	}

	if (childPid == 0)
	{
		int result = func(5);
		exit(result);
	}

	
	if (wait(&status) == -1)
	{
		perror("wait error");
		exit(EXIT_FAILURE);
	}

	if (WIFEXITED(status))
	{
		int childExitCode = WEXITSTATUS(status);
		printf("Child process returned: %d\n", childExitCode);
	}
	else
	{
		printf("Child did not exit normally\n");
	}

	exit(EXIT_SUCCESS);
}

