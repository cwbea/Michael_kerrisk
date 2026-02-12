#include <sys/stat.h>
#include <fcntl.h>
#include <libgen.h>
#include <termios.h>
#include <sys/select.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pty_fork.h"
#include "tty_functions.h"
#include "tlpi_hdr.h"

#define BUF_SIZE 256
#define MAX_SNAME 1000

struct termios ttyOrig;

static void ttyReset(void)
{
	if (tcsetattr(STDIN_FILENO, TCSANOW, &ttyOrig) == -1)
		errExit("tcsetattr");
}

int main(int argc, char *argv[])
{
	char slaveName[MAX_SNAME];
	int masterFd;
	struct winsize ws;
	fd_set inFds;
	char buf[BUF_SIZE];
	ssize_t numRead;
	pid_t childPid;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s program [args...]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	if (tcgetattr(STDIN_FILENO, &ttyOrig) == -1)
		errExit("tcgetattr");

	if (ioctl(STDIN_FILENO, TIOCGWINSZ, &ws) < 0)
		errExit("ioctl-TIOCGWINSZ");
	
	childPid = ptyFork(&masterFd, slaveName, MAX_SNAME, &ttyOrig, &ws);
	if (childPid == -1)
		errExit("ptyFork");

	if (childPid == 0)
	{
		execvp(argv[1], &argv[1]);
	}

	//parent process continues here to relay data
	
	ttySetRaw(STDIN_FILENO, &ttyOrig);

	if (atexit(ttyReset) != 0)
		errExit("atexit");

	//main relay loop transfers data bidrectionally
	for (;;)
	{
		FD_ZERO(&inFds);
		FD_SET(STDIN_FILENO, &inFds);
		FD_SET(masterFd, &inFds);

		if (select(masterFd + 1, &inFds, NULL, NULL, NULL) == -1)
			errExit("select");

		if (FD_ISSET(STDIN_FILENO, &inFds))
		{
			numRead = read(STDIN_FILENO, buf, BUF_SIZE);
			if (numRead <= 0)
				exit(EXIT_SUCCESS);

			if (write(masterFd, buf, numRead) != numRead)
				fatal("partial/failed write (masterFd)");
		}

		if (FD_ISSET(masterFd, &inFds))
		{
			numRead = read(masterFd, buf, BUF_SIZE);
			if (numRead <= 0)
				exit(EXIT_SUCCESS);

			if (write(STDOUT_FILENO, buf, numRead) != numRead)
				fatal("partial/failed write (STDOUT_FILENO)");
		}
	}
}








