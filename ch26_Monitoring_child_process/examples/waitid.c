#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int main()
{
	pid_t childPid;
	siginfo_t info;

	childPid = fork();

	if (childPid == -1)
		errExit("fork");

	if (childPid == 0)
	{
		printf("Child (PID=%d): sleeping for 2 seconds...\n", getpid());
		sleep(2);
		printf("Child (PID=%d): Exiting now.\n", getpid());
		exit(42);
	}

	printf("Parent (PID=%d): Checking if child has exited using waitid() with WNOHANG...\n",
			getpid());

	memset(&info, 0, sizeof(siginfo_t));

	if (waitid(P_PID, childPid, &info, WEXITED | WNOHANG) == -1)
	{
		errExit("waitid");
	}

	if (info.si_pid == 0)
	{
		printf("Parent: Child has not exited yet. (Non-blocking check)\n");
	}
	else
	{
		printf("Parent: Child (PID=%d) changed state.\n", info.si_pid);
		printf("  si_code = %d\n", info.si_code);
		printf("  si_status = %d\n", info.si_status);
	}

	memset(&info, 0, sizeof(siginfo_t));
	if (waitid(P_PID, childPid, &info, WEXITED) == -1)
	{
		errExit("waitid");
	}

	printf("Parent: Final child (PID=%d) exit info:\n", info.si_pid);
	if (info.si_code == CLD_EXITED)
	{
		printf("  Child exited normally with status %d\n", info.si_status);
	}
	else if (info.si_code == CLD_KILLED || info.si_code == CLD_DUMPED)
	{
		printf("  Child was killed by signal %d\n", info.si_status);
	}

	return 0;
}

