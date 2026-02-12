#include <sys/stat.h>
#include <fcntl.h>
#include <libgen.h>
#include <termios.h>
#include <sys/wait.h>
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
	char *shell;
	int masterFd, scriptFd;
	struct winsize ws;
	char buf[BUF_SIZE];
	ssize_t numRead;
	pid_t childPid;
	pid_t readerPid, writerPid;

	if (tcgetattr(STDIN_FILENO, &ttyOrig) == -1)
		errExit("tcgetattr");

	if (ioctl(STDIN_FILENO, TIOCGWINSZ, &ws) < 0)
		errExit("ioctl-TIOCGWINSZ");

	childPid = ptyFork(&masterFd, slaveName, MAX_SNAME, &ttyOrig, &ws);
	if (childPid == -1)
		errExit("ptyFork");

	if (childPid == 0)
	{
		shell = getenv("SHELL");
		if (shell == NULL || *shell == '\0')
			shell = "/bin/sh";

		execlp(shell, shell, (char *) NULL);
		errExit("execlp");
	}

	//parent creates two processes for bidirectional data transfer
	
	scriptFd = open((argc > 1) ? argv[1] : "typescript", O_WRONLY | O_CREAT | O_TRUNC,
			S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);

	if (scriptFd == -1)
		errExit("open typescript");

	ttySetRaw(STDIN_FILENO, &ttyOrig);

	if (atexit(ttyReset) != 0)
		errExit("atexit");

	//fork first process for terminal to pty transfer
	readerPid = fork();

	if (readerPid == -1)
		errExit("fork");

	if (readerPid == 0)
	{
		close(scriptFd);

		for (;;)
		{
			numRead = read(STDIN_FILENO, buf, BUF_SIZE);
			if (numRead <= 0)
				exit(EXIT_SUCCESS);

			if (write(masterFd, buf, numRead) != numRead)
				fatal("partial/failed write (masterFd)");
		}
	}

	writerPid = fork();

	if (writerPid == -1)
		errExit("fork");

	if (writerPid == 0)
	{
		for (;;)
		{
			numRead = read(masterFd, buf, BUF_SIZE);
			if (numRead <= 0)
				exit(EXIT_SUCCESS);

			if (write(STDOUT_FILENO, buf, numRead) != numRead)
				fatal("partial/failed write (STDOUT_FILENO)");

			if (write(scriptFd, buf, numRead) != numRead)
				fatal("partual/failed write (scriptfd)");
		}
	}

	close(scriptFd);
	close(masterFd);

	wait(NULL);
	wait(NULL);

	exit(EXIT_SUCCESS);
}




