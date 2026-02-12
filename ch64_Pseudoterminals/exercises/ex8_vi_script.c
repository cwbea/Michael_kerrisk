#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "pty_fork.h"
#include "tty_functions.h"
#include "tlpi_hdr.h"

#define BUF_SIZE 256
#define MAX_SNAME 1000
#define MAX_CMD_LEN 512
#define CHAR_DELAY 10000
#define CMD_DELAY 100000

struct termios ttyOrig;
volatile sig_atomic_t viRunning = 1;
int ttyModified = 0;

static void sigchldHandler(int sig)
{
	(void) sig;
	
	int savedErrno = errno;
	int status;

	if (waitpid(-1, &status, WNOHANG) > 0)
	{
		viRunning = 0;
	}

	errno = savedErrno;
}

//ensures terminal is restored on interrupt
static void sigintHandler(int sig)
{
	(void) sig;

	if (ttyModified)
	{
		tcsetattr(STDIN_FILENO, TCSANOW, &ttyOrig);
	}

	printf("\nInterrupted by user\n");
	exit(EXIT_FAILURE);
}


//reset terminal mode on program exit
//restores terminal to original state
static void ttyReset(void)
{
	if (ttyModified)
	{
		if (tcsetattr(STDIN_FILENO, TCSANOW, &ttyOrig) == -1)
		errExit("tcsetattr");
	}
}

//send single char to vi through PTY
void sendChar(int masterFd, char c)
{
	if (write(masterFd, &c, 1) != 1)
	{
		perror("write char");
		exit(EXIT_FAILURE);
	}

	usleep(CHAR_DELAY);
}

//send complete string to vi char by char
//simulates typing entire command or text
void sendString(int masterFd, const char *str)
{
	while (*str)
	{
		sendChar(masterFd, *str);
		str++;
	}
}

//send command to vi and wait for completion
//does not append Enter automatically
void sendCommand(int masterFd, const char *cmd)
{
	printf("Sending command: %s\n", cmd);

	sendString(masterFd, cmd);

	usleep(CMD_DELAY);
}


//process escape sequences to actual chars in script cmds
//converts \n, \t, \e to actual characters
char *processEscapes(const char *input)
{
	char *output = malloc(strlen(input) + 1);
	if (output == NULL)
	{
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	const char *in = input;
	char *out = output;

	while (*in)
	{
		if (*in == '\\' && *(in + 1))
		{
			in++;

			switch (*in)
			{
				case 'n':
					*out++ = '\n';
					break;

				case 't':
					*out++ = '\t';
					break;

				case 'r':
					*out++ = '\r';
					break;

				case 'e':
					*out++ = 27;
					break;

				case '\\':
					*out++ = '\\';
					break;

				default:
					*out++ = '\\';
					*out++ = *in;
					break;
			}

			in++;
		}
		else
		{
			*out++ = *in++;
		}
	}

	*out = '\0';

	return output;
}

//execute script file containing vi cmds
//reads and processes cmds line by line
void executeScript(int masterFd, const char *scriptFile)
{
	FILE *fp;
	char line[MAX_CMD_LEN];
	char *cmd;

	fp = fopen(scriptFile, "r");
	if (fp == NULL)
	{
		perror("fopen script");
		exit(EXIT_FAILURE);
	}

	printf("Executing script: %s\n", scriptFile);

	while (fgets(line, sizeof(line), fp) != NULL)
	{
		if (!viRunning)
		{
			printf("Vi terminated, stopping script execution\n");
			break;
		}

		line[strcspn(line, "\n")] = '\0';

		char *comment = strchr(line, '#');
		if (comment != NULL)
		{
			*comment = '\0';
		}

		//remove whitespace from line
		int len = strlen(line);
		
		//loop backwards removing whitespace
		while (len > 0 && isspace((unsigned char)line[len - 1]))
		{
			line[--len] = '\0'; 
		}


		if (strlen(line) == 0)
			continue;

		if (strncmp(line, "SLEEP ", 6) == 0)
		{
			int ms = atoi(line + 6);
			printf("Sleeping for %d ms\n", ms);
			usleep(ms * 1000);
			continue;
		}

		if (strncmp(line, "WAIT ", 5) == 0)
		{
			int sec = atoi(line + 5);
			printf("Waiting for %d seconds\n", sec);
			sleep(sec);
			continue;
		}

		cmd = processEscapes(line);

		sendCommand(masterFd, cmd);

		free(cmd);
	}

	fclose(fp);

	printf("Script execution completed\n");
}

//monitor output from vi and display it
//Monitors PTY master for vi's output
void monitorOutput(int masterFd)
{
	char buf[BUF_SIZE];
	ssize_t numRead;
	fd_set readfds;
	struct timeval timeout;

	while (viRunning)
	{
		FD_ZERO(&readfds);
		FD_SET(masterFd, &readfds);

		timeout.tv_sec = 0;
		timeout.tv_usec = 100000;

		int ret = select(masterFd + 1, &readfds, NULL, NULL, &timeout);
		if (ret == -1)
		{
			if (errno == EINTR)
				continue;
			perror("select");
			break;
		}

		if (ret == 0)
			continue;

		if (FD_ISSET(masterFd, &readfds))
		{
			numRead = read(masterFd, buf, BUF_SIZE);
			if (numRead <= 0)
				break;

			if (write(STDOUT_FILENO, buf, numRead) != numRead)
			{
				perror("write to stdout");
				break;
			}
		}
	}
}


int main(int argc, char *argv[])
{
	int masterFd;
	char slaveName[MAX_SNAME];
	struct winsize ws;
	pid_t childPid;
	struct sigaction sa;
	char *editFile = NULL;
	char *scriptFile = NULL;

	if (argc < 3)
	{
		fprintf(stderr, "Usage: %s <file-to-edit> <script-file>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	editFile = argv[1];
	scriptFile = argv[2];

	if (tcgetattr(STDIN_FILENO, &ttyOrig) == -1)
	{
		fprintf(stderr, "No terminal detected, using defaults\n");
		ws.ws_row = 24;
		ws.ws_col = 80;
	}
	else
	{
		ttyModified = 1;

		if (ioctl(STDIN_FILENO, TIOCGWINSZ, &ws) < 0)
		{
			ws.ws_row = 24;
			ws.ws_col = 80;
		}

		if (atexit(ttyReset) != 0)
		{
			perror("atexit");
			exit(EXIT_FAILURE);
		}
	}

	//configure signal handler for child termination
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sigchldHandler;

	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	//configure signal handler for interrupt signal
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = sigintHandler;

	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}


	childPid = ptyFork(&masterFd, slaveName, MAX_SNAME, &ttyOrig, &ws);
	if (childPid == -1)
	{
		perror("ptyFork");
		exit(EXIT_FAILURE);
	}

	if (childPid == 0)
	{
		execlp("vi", "vi", editFile, (char *) NULL);
		perror("execlp");
		exit(EXIT_FAILURE);
	}

	printf("Vi started with PID %ld\n", (long) childPid);
	printf("Editing file: %s\n", editFile);
	printf("Using script: %s\n", scriptFile);

	usleep(500000);

	executeScript(masterFd, scriptFile);

	printf("Waiting for vi to complete...\n");

	monitorOutput(masterFd);

	waitpid(childPid, NULL, 0);

	close(masterFd);

	printf("\nVi script execution finished\n");

	return EXIT_SUCCESS;
}








	










