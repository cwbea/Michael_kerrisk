#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

static int global_data = 111;

int main(void)
{
	int local_stack = 222;
	pid_t child_process_id;

	switch(child_process_id = fork())
	{
		case -1:
			perror("fork error");
			exit(EXIT_FAILURE);

		case 0:
			global_data *= 3;
			local_stack *= 3;
			break;

		default:
			sleep(3);
			break;
	}

	printf("PID=%ld %s global_data=%d local_stack=%d\n",
			(long) getpid(),
			(child_process_id == 0) ? "(child)" : "(parent)",
			global_data, local_stack);

	exit(EXIT_SUCCESS);
}

