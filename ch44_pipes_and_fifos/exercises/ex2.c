/* Implementing popen and pclose */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_POPEN 256

struct popen_entry
{
	pid_t pid;
	FILE *fp;
};

static struct popen_entry popen_table[MAX_POPEN];

FILE *mypopen(const char *command, const char *type)
{
	int pipefd[2];
	pid_t pid;

	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		return NULL;
	}

	int read_mode = (type[0] == 'r'); 

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		close(pipefd[0]);
		close(pipefd[1]);
		return NULL;
	}

	if (pid == 0)
	{
		if (read_mode)
		{
			close(pipefd[0]);
			dup2(pipefd[1], STDOUT_FILENO);
			close(pipefd[1]);
		}
		else
		{
			close(pipefd[1]);
			dup2(pipefd[0], STDIN_FILENO);
			close(pipefd[0]);
		}

		execlp("/bin/sh", "sh", "-c", command, (char *)NULL);
		perror("execlp");
		exit(1);
	}
	
	//parent process
	FILE *fp;
	if (read_mode)
	{
		close(pipefd[1]);
		fp = fdopen(pipefd[0], "r");
	}
	else
	{
		close(pipefd[0]);
		fp = fdopen(pipefd[1], "w");
	}

	//store pid in table for pclose()
	int fd = fileno(fp);
	if (fd < MAX_POPEN)
	{
		popen_table[fd].pid = pid;
		popen_table[fd].fp = fp;
	}

	return fp;
}


int mypclose(FILE *fp)
{
	if (fp == NULL)
		return -1;

	int fd = fileno(fp);
	pid_t pid = -1;

	if (fd >= MAX_POPEN)
	{
		fprintf(stderr, "myclose: file descriptor too large\n");
		return -1;
	}

	if (fd < MAX_POPEN)
		pid = popen_table[fd].pid;

	fclose(fp);

	int status = -1;

	if (pid > 0)
	{
		waitpid(pid, &status, 0);
		popen_table[fd].pid = 0;
		popen_table[fd].fp = NULL;
	}

	return status;
}



int main()
{
	FILE *fp = mypopen("ls -l", "r");
	if (!fp)
	{
		perror("mypopen failed");
		return 1;
	}

	char buffer[128];
	while (fgets(buffer, sizeof(buffer), fp))
	{
		fputs(buffer, stdout);
	}

	int status = mypclose(fp);
	printf("Child exited with status %d\n", WEXITSTATUS(status));

	exit(EXIT_SUCCESS);
}

