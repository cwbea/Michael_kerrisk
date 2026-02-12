#include <sys/stat.h>
#include <fcntl.h>
#include <libgen.h>
#include <termios.h>
#include <signal.h>
#include <sys/select.h>
#include <time.h>
#include "pty_fork.h"
#include "tty_functions.h"
#include "tlpi_hdr.h"

#define BUF_SIZE 256
#define MAX_SNAME 1000

struct termios ttyOrig;

static int masterFdGlobal;

static void ttyReset(void)
{
	if (tcsetattr(STDIN_FILENO, TCSANOW, &ttyOrig) == -1)
		errExit("tcsetattr");
}

static void sigwinchHandler(int sig)
{
	(void) sig;
	struct winsize ws;

	if (ioctl(STDIN_FILENO, TIOCGWINSZ, &ws) == -1)
		return;

	if (ioctl(masterFdGlobal, TIOCSWINSZ, &ws) == -1)
		return;
}

static void writeTimeStamp(int scriptFd, const char *message)
{
	char timeBuf[200];
	time_t t;
	struct tm *tm;

	t = time(NULL);
	tm = localtime(&t);

	if (tm == NULL)
		return;

	snprintf(timeBuf, sizeof(timeBuf), "%s %s", message, asctime(tm));

	write(scriptFd, timeBuf, strlen(timeBuf));
}

int main(int argc, char *argv[])
{
	char slaveName[MAX_SNAME];
	char *shell;
	int masterFd, scriptFd;
	struct winsize ws;
	fd_set inFds;
	char buf[BUF_SIZE];
	ssize_t numRead;
	pid_t childPid;
	struct sigaction sa;

	if (tcgetattr(STDIN_FILENO, &ttyOrig) == -1)
		errExit("tcgetattr");

	if (ioctl(STDIN_FILENO, TIOCGWINSZ, &ws) == -1)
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

	//parent relays data between terminal and pty
	
	scriptFd = open((argc > 1) ? argv[1] : "typescript", O_WRONLY | O_CREAT | O_TRUNC,
		 S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);

	if (scriptFd == -1)
		errExit("open typescript");

	writeTimeStamp(scriptFd, "Script started On");

	masterFdGlobal = masterFd;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sigwinchHandler;
	if (sigaction(SIGWINCH, &sa, NULL) == -1)
		errExit("sigaction");

	ttySetRaw(STDIN_FILENO, &ttyOrig);

	if (atexit(ttyReset) != 0)
		errExit("atexit");

	for (;;)
	{
		FD_ZERO(&inFds);
		FD_SET(STDIN_FILENO, &inFds);
		FD_SET(masterFd, &inFds);

		if (select(masterFd + 1, &inFds, NULL, NULL, NULL) == -1)
		{
			if (errno == EINTR)
				continue;
			errExit("select");
		}

		if (FD_ISSET(STDIN_FILENO, &inFds))
		{
			numRead = read(STDIN_FILENO, buf, BUF_SIZE);
			if (numRead <= 0)
			{
				writeTimeStamp(scriptFd, "script done on");
				exit(EXIT_SUCCESS);
			}

			if (write(masterFd, buf, numRead) != numRead)
				fatal("partial/failed write (masterFd)");
		}

		if (FD_ISSET(masterFd, &inFds))
		{
			numRead = read(masterFd, buf, BUF_SIZE);
			if (numRead <= 0)
			{
				writeTimeStamp(scriptFd, "Script done on");
				exit(EXIT_SUCCESS);
			}

			if (write(STDOUT_FILENO, buf, numRead) != numRead)
				fatal("partial/failed write (STDOUT_FILENO)");

			if (write(scriptFd, buf, numRead) != numRead)
				fatal("partial/failed write (scriptFd)");
		}
	}
}



		





