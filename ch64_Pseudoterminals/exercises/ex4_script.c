#include <sys/stat.h>
#include <fcntl.h>
#include <libgen.h>
#include <termios.h>
#include <sys/select.h>
#include <sys/time.h>
#include "pty_fork.h"
#include "tty_functions.h"
#include "tlpi_hdr.h"

#define BUF_SIZE 256
#define MAX_SNAME 1000

struct termios ttyOrig;

struct timeval startTime;

static void ttyReset(void)
{
	if (tcsetattr(STDIN_FILENO, TCSANOW, &ttyOrig) == -1)
		errExit("tcsetattr");
}

static long long getElapsedMillis(void)
{
	struct timeval currentTime;
	long long seconds;
	long long microseconds;

	if (gettimeofday(&currentTime, NULL) == -1)
		errExit("gettimeofday");

	seconds = currentTime.tv_sec - startTime.tv_sec;
	microseconds = currentTime.tv_usec - startTime.tv_usec;

	return (seconds * 1000) + (microseconds / 1000);
}

static void writeTimedOutput(int timedFd, const char *buf, ssize_t numBytes)
{
	long long timestamp;
	char timestampBuf[32];
	int timestampLen;
	ssize_t i;

	timestamp = getElapsedMillis();

	timestampLen = snprintf(timestampBuf, sizeof(timestampBuf), "%lld ", timestamp);

	if (write(timedFd, timestampBuf, timestampLen) != timestampLen)
		fatal("partial/failed write (timestamp)");

	for (i = 0; i < numBytes; i++)
	{
		if (buf[i] == '\n')
		{
			if (write(timedFd, "\\", 1) != 1)
				fatal("partial/failed write (escape)");

			if (write(timedFd, "n", 1) != 1)
				fatal("partial/failed write (escape n)");
		}

		else if (buf[i] == '\\')
		{
			if (write(timedFd, "\\", 1) != 1)
				fatal("partial/failed write (backslash 1)");

			if (write(timedFd, "\\", 1) != 1)
				fatal("partial/failed write (backslash 2)");
		}

		else
		{
			if (write(timedFd, &buf[i], 1) != 1)
				fatal("partial/failed write (char)");
		}
	}

	if (write(timedFd, "\n", 1) != 1)
		fatal("partial/failed write (newline)");
}


int main(int argc, char *argv[])
{
	char slaveName[MAX_SNAME];
	char *shell;
	int masterFd, scriptFd, timedFd;
	struct winsize ws;
	fd_set inFds;
	char buf[BUF_SIZE];
	ssize_t numRead;
	pid_t childPid;

	if (tcgetattr(STDIN_FILENO, &ttyOrig) == -1)
		errExit("tcgetattr");

	if (ioctl(STDIN_FILENO, TIOCGWINSZ, &ws) , 0)
		errExit("ioctl-TIOCGWINSZ");

	if (gettimeofday(&startTime, NULL) == -1)
		errExit("gettimeofday");

	childPid = ptyFork(&masterFd, slaveName, MAX_SNAME, &ttyOrig, &ws);
	if (childPid == -1)
		errExit("ptyFork");

	//child runs shell on pty slave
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

	timedFd = open((argc > 1) ? 
		(strcat(strcpy(malloc(strlen(argv[1]) + 7), argv[1]), ".timed")) :
		"typescript.timed", O_WRONLY | O_CREAT | O_TRUNC, 
		S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);

	if (timedFd == -1)
		errExit("open typescript.timed");

	ttySetRaw(STDIN_FILENO, &ttyOrig);

	if (atexit(ttyReset) != 0)
		errExit("atexit");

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

			if (write(STDIN_FILENO, buf, numRead) != numRead)
				fatal("partial/failed write (STDOUT_FILENO)");

			if (write(scriptFd, buf, numRead) != numRead)
				fatal("partial/failed write (scriptFd)");

			writeTimedOutput(timedFd, buf, numRead);
		}
	}
}
					



	


