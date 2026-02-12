#define _XOPEN_SOURCE 500

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>

int main(void)
{
	pid_t fork_ret;
	pid_t sid_val;
	pid_t pgid_val;
	pid_t pid_val;
	int fd_tty;

	fork_ret = fork();

	if (fork_ret == -1)
	{
		fprintf(stderr, "fork() failed: %s\n", strerror(errno));
		exit(EXIT_FAILURE);
	}

	if (fork_ret != 0)
	{
		_exit(EXIT_SUCCESS);
	}

	//child process
	if (setsid() == -1)
	{
		fprintf(stderr, "setsid() failed: %s\n", strerror(errno));
		exit(EXIT_FAILURE);
	}

	pid_val = getpid();
	pgid_val = getpgrp();
	sid_val = getsid(0);

	printf("PID=%ld, PGID=%ld, SID=%ld\n", (long) pid_val, (long) pgid_val,
			(long) sid_val);


	fd_tty = open("/dev/tty", O_RDWR);
	if (fd_tty == -1)
	{
		fprintf(stderr, "ope(\"/dev/tty\") failed: %s\n", 
				strerror(errno));
	}
	else
	{
		printf("/dev/tty opened successfully (fd=%d) closing it now.\n",				fd_tty);

		close(fd_tty);
	}

	exit(EXIT_SUCCESS);
}



