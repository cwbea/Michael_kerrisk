#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 200

static void alarmHandler(int signalNumber)
{
	(void) signalNumber;

	printf("Caught SIGALRM signal\n");
}

int main(int argc, char *argv[])
{
	struct sigaction action;
	char inputBuffer[BUFFER_SIZE];
	ssize_t bytesRead;
	int savedErrno;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s [num-secs [restart-flag]]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	action.sa_flags = (argc > 2) ? SA_RESTART : 0;
	sigemptyset(&action.sa_mask);
	action.sa_handler = alarmHandler;

	if (sigaction(SIGALRM, &action, NULL) == -1)
	{
		perror("sigaction failed");
		exit(EXIT_FAILURE);
	}

	alarm((argc > 1) ? atoi(argv[1]) : 10);

	bytesRead = read(STDIN_FILENO, inputBuffer, BUFFER_SIZE - 1);

	savedErrno = errno;

	alarm(0);

	errno = savedErrno;

	if (bytesRead == -1)
	{
		if (errno == EINTR)
		{
			printf("Read operation timed out\n");
		}
		else
		{
			perror("read failed");
		}
	}
	else
	{
		printf("Successful read (%ld bytes): %.*s\n",
				(long) bytesRead, (int) bytesRead, inputBuffer);
	}

	exit(EXIT_SUCCESS);
}

