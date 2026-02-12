/* A BIDIRECTIONAL PIPE */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main()
{
	int pipe_parent_to_child[2];
	int pipe_child_to_parent[2];

	if (pipe(pipe_parent_to_child) == -1)
	{
		perror("pipe");
		exit(EXIT_FAILURE);
	}

	if (pipe(pipe_child_to_parent) == -1)
	{
		perror("pipe");
		exit(EXIT_FAILURE);
	}

	pid_t child_pid = fork();

	if (child_pid < 0)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (child_pid == 0)
	{
		close(pipe_parent_to_child[1]);
		close(pipe_child_to_parent[0]);

		char buffer[BUFFER_SIZE];
		ssize_t nbytes;

		while ((nbytes = 
			read(pipe_parent_to_child[0], buffer, BUFFER_SIZE)) > 0)
		{
			for (ssize_t i = 0; i < nbytes; i++)
			{
				buffer[i] = toupper((unsigned char)buffer[i]);
			}

			write(pipe_child_to_parent[1], buffer, nbytes);
		}

		close(pipe_parent_to_child[0]);
		close(pipe_child_to_parent[1]);
		exit(EXIT_SUCCESS);
	}
	else
	{
		//parent process
		close(pipe_parent_to_child[0]);
		close(pipe_child_to_parent[1]);

		char buffer[BUFFER_SIZE];

		while (fgets(buffer, BUFFER_SIZE, stdin) !=  NULL)
		{
			write(pipe_parent_to_child[1], buffer, strlen(buffer));

			ssize_t nbytes =  
				read(pipe_child_to_parent[0], buffer, BUFFER_SIZE);
			
			if (nbytes > 0)
			{
				write(STDOUT_FILENO, buffer, nbytes);
			}
		}

		close(pipe_parent_to_child[1]);
		close(pipe_child_to_parent[0]);
	}

	wait(NULL);
	exit(EXIT_SUCCESS);
}






			

