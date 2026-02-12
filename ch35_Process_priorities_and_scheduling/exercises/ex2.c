#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sched.h>

int main(int argc, char *argv[])
{
	if (argc < 4)
	{
		fprintf(stderr, "Usage: %s policy priority command [arg...]\n",
				argv[0]);
		exit(EXIT_FAILURE);
	}

	char policy = argv[1][0];
	char **command = &argv[3];
	int priority = atoi(argv[2]);


	//debug print
	printf("Policy: %c\n", policy);
	printf("Priority: %d\n", priority);
	printf("Command to run: %s\n", command[0]);


	//parse scheduling policy
	if (argv[1][0] == 'r')
		policy = SCHED_RR;
	
	else if (argv[1][0] == 'f')
		policy = SCHED_FIFO;
	
	else
	{
		fprintf(stderr, "Unknown policy: %s (use 'r' or 'f')\n", argv[1]);
		exit(EXIT_FAILURE);
	}

	//fill sched_param strct
	struct sched_param sp;
	sp.sched_priority = priority;

	//Apply scheduling policy to this process
	if (sched_setscheduler(0, policy, &sp) == -1)
	{
		perror("sched_setscheduler");
		exit(EXIT_FAILURE);
	}

	printf("Scheduling policy set successfully.\n");
	
	//drop root priviledges (important for security)
	if (setuid(getuid()) == -1)
	{
		perror("setuid");
		exit(EXIT_FAILURE);
	}

	//char **command = &argv[3]; preferably declared here but already done.

	//replace this process with the requested command
	execvp(command[0], command);

	perror("execvp");
	exit(EXIT_FAILURE);
}
	
