#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>

int main()
{
	pid_t pid;
	pid_t pgid;
	pid_t sid;

	pid = getpid();
	pgid = getpgrp();

	printf("Process PID = %d, PGID = %d\n", pid, pgid);

	if (pid == pgid)
	{
		printf("This process is the process group leader.\n");
	}
	else
	{
		printf("This process is not the process group leader.\n");
	}

	sid = setsid();

	if (sid == -1)
	{
		perror("setsid failed");
	}
	else
	{
		printf("setsid succeeded (not expected). New SID = %d\n", sid);
	}

	return 0;
}
