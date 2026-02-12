#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "become_daemon.h"
#include "tlpi_hdr.h"

int becomeDaemon(int flags)
{
	int maxfd, fd;

	switch (fork())
	{
		case -1:
			return -1;

		//child (daemon) falls through
		case 0:
			break;

		//parent exits immediately
		default:
			_exit(EXIT_SUCCESS);
	}

	//become leader of a new session
	if (setsid() == -1)
		return -1;

	//second fork to make sure the process is not a session leader
	switch (fork())
	{
		case -1:
			return -1;

		//child (daemon) continues
		case 0:
			break;

		//parent exits
		default:
			_exit(EXIT_SUCCESS);
	}

	//if we are not skipping umask, clear file mode creation mask
	if (!(flags & BD_NO_UMASK0))
		umask(0);

	//if we are not skipping chdir, change working directory to root
	if (!(flags & BD_NO_CHDIR))
		chdir("/");

	//if we are not skipping closing files, close all open file descriptors
	if (!(flags & BD_NO_CLOSE_FILES))
	{
		//get max no of fds
		maxfd = sysconf(_SC_OPEN_MAX);
		
		//if indeterminate, use fallback
		if (maxfd == -1)
			maxfd = BD_MAX_CLOSE;

		//close every file descriptor in range
		for (fd = 0; fd < maxfd; fd++)
			close(fd);
	}

	//if we are not skipping reopening std fds, reopen stdin/out/err to /dev/null
	if (!(flags & BD_NO_REOPEN_STD_FDS))
	{
		//close stdin
		close(STDIN_FILENO);

		//reopen stdin as /dev/null
		fd = open("/dev/null", O_RDWR);

		//if it didn't become fd 0, error
		if (fd != STDIN_FILENO)
			return -1;

		//duplicate fd 0 to fd 1 (stdout)
		if (dup2(STDIN_FILENO, STDOUT_FILENO) != STDOUT_FILENO)
			return -1;

		//duplicate fd 0 to fd 2 (stderr)
		if (dup2(STDIN_FILENO, STDERR_FILENO) != STDERR_FILENO)
			return -1;
	}

	return 0;
}



	






	



