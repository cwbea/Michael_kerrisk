#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>

int main(void)
{
	char buf[100];
	pid_t childPid;

	printf("Parent: PID=%ld, PGID=%ld\n", (long)getpid(), (long)getpgrp());

	childPid = fork();

	if (childPid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (childPid == 0)
	{
		if (setpgid(0, 0) == -1)
		{
			perror("setpgid");
			exit(EXIT_FAILURE);
		}

		sleep(2);

		//At this point, parent has exited, making this process an orphan

		printf("Child: Attempting read() from controlling terminal...\n");

		ssize_t numRead = read(STDIN_FILENO, buf, sizeof(buf));
		if (numRead == -1)
		{
			printf("Child: read() failed. errno=%d (%s)\n", errno,
					strerror(errno));
			
			if (errno == EIO)
			{
				printf("Child: Verified! Orphaned process group causes"
						" EIO on terminal read.\n");
			}

			exit(EXIT_FAILURE);
		}
		
		else
		{
			printf("Child: read() succeeded, got %zd bytes\n", numRead);
		}

		exit(EXIT_SUCCESS);
	}
	
	else
	{
		printf("Parent: exiting now, child will be orphaned...\n");
		exit(EXIT_SUCCESS);
	}
	
	exit(EXIT_SUCCESS);
}

		
