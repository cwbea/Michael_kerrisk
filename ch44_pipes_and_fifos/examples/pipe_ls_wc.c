#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
	int pfd[2];

	if (pipe(pfd) == -1)
	{
		perror("pipe");
		exit(EXIT_FAILURE);
	}

	//fork the first child to run ls
	pid_t pid1 = fork();
	if (pid1 == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid1 == 0)
	{
		close(pfd[0]);

		if (pfd[1] != STDOUT_FILENO)
		{
			dup2(pfd[1], STDOUT_FILENO); //redirect stdout to pipe
			close(pfd[1]);     //close original write descriptor
		}

		execlp("ls", "ls", (char *)NULL);
		perror("execlp ls");
		exit(EXIT_FAILURE);
	}

	//fork the second child to run wc - l
	pid_t pid2 = fork();
	if (pid2 == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid2 == 0)
	{
		close(pfd[1]);

		if (pfd[0] != STDIN_FILENO)
		{
			dup2(pfd[0], STDIN_FILENO);
			close(pfd[0]);
		}

		execlp("wc", "wc", "-l", (char *)NULL);
		perror("execlp wc");
		exit(EXIT_FAILURE);
	}

	//parent doesn't read or write itself, so close both ends
	close(pfd[0]);
	close(pfd[1]);

	//parent waits for both children to finish
	if (wait(NULL) == -1)
	{
		perror("wait");
		exit(EXIT_FAILURE);
	}

	if (wait(NULL) == -1)
	{
		perror("wait");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}


	

