#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include "print_wait_status.h"

int main(int argc, char *argv[])
{
	int status;
	pid_t childPid;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s [exit-status]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	switch (fork())
	{
		case -1:
			perror("fork");
			exit(EXIT_FAILURE);

		case 0:
			printf("Child started with PID = %ld\n", (long) getpid());

			if (argc > 1)
			{
				exit(atoi(argv[1]));
			}

			else
			{
				for (;;)
					pause();
			}
			
			//not normally reached
			exit(EXIT_FAILURE);

		default:
			for (;;)
			{
				childPid = waitpid(-1, &status, 
						WUNTRACED
#ifdef WCONTINUED
						| WCONTINUED
#endif
						);

				if (childPid == -1)
				{
					perror("waitpid");
					exit(EXIT_FAILURE);
				}

				printf("waitpid() returned: PID=%ld; status=0x%04x (%d, %d)\n",
						(long) childPid,
						(unsigned int) status,
						status >> 8,
						status & 0xff);

				printWaitStatus(NULL, status);

				if (WIFEXITED(status) || WIFSIGNALED(status))
					exit(EXIT_SUCCESS);
			}
	}
}



