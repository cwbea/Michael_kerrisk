#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <string.h>

int main()
{
	pid_t childPid;
	pid_t pipelinePgid;

	pipelinePgid = getpid();
	printf("Shell/Parent (PID %d) will use PGID %d for the pipeline\n",
			getpid(), pipelinePgid);

	childPid = fork();

	switch(childPid)
	{
		case -1:
			perror("fork failed");
			exit(EXIT_FAILURE);

		case 0:
			if (setpgid(0, pipelinePgid) == -1)
			{
				fprintf(stderr, "Child (PID %d) failed to join"
					 "PGID %d: %s\n", getpid(),
					pipelinePgid, strerror(errno));
			}

			else
			{
				printf("Child (PID %d) joined process group" 
					  "%d\n", getpid(), pipelinePgid);
			}

			//simulating child exec()
			printf("Child (PID %d) would now exec() the required"
				  "program...\n", getpid());

			exit(EXIT_SUCCESS);

		
		default:
			if (setpgid(childPid, pipelinePgid) == -1 &&
					errno != EACCES)
			{
				fprintf(stderr, "Parent (PID %d) failed to"
					 "assign child %d to PGID %d:%s\n",
					getpid(), childPid, pipelinePgid, 
					strerror(errno));
			}

			else
			{
				printf("Parent (PID %d) assigned child %d"
					  "to process group %d\n", getpid(), 
					childPid, pipelinePgid);
			}

			//parent continues doing shell work
			printf("Parent (PID %d) continues shell operations..\n",
			getpid());
			break;
	}

	return 0;
}


