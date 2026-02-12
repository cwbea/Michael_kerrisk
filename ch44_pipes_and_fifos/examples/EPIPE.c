#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <signal.h>

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int main(void)
{
	int filedes[2];
	const char *msg = "This will cause EPIPE\n";

	//signal(SIGPIPE, SIG_IGN); -> uncomment if you care to see error msg

	if (pipe(filedes) == -1)
		errExit("pipe");

	switch (fork())
	{
		case -1:
			errExit("fork");
			exit(EXIT_FAILURE);

		case 0:
			close(filedes[0]);
			close(filedes[1]);
			_exit(0);

		default:
			close(filedes[0]);
			sleep(2);
			if (write(filedes[1], msg, strlen(msg)) == -1)
				perror("write");
			break;
	}

	exit(EXIT_SUCCESS);
}
