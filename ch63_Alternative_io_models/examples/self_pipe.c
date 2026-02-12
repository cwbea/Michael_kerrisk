#include <sys/time.h>
#include <sys/select.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include "tlpi_hdr.h"

static int pfd[2];

static void handler(int sig)
{
	(void) sig;

	int savedErrno;
	savedErrno = errno;

	if (write(pfd[1], "x", 1) == -1 && errno != EAGAIN)
		errExit("write");

	errno = savedErrno;
}

int main()
{
	fd_set readfds;
	int ready, nfds, flags;
	struct timeval timeout;
	struct timeval *pto;
	struct sigaction sa;
	char ch;

	FD_ZERO(&readfds);
	nfds = 0;

	timeout.tv_sec = 10;
	timeout.tv_usec = 0;

	pto = &timeout;

	if (pipe(pfd) == -1)
		errExit("pipe");

	FD_SET(pfd[0], &readfds);

	nfds = MAX(nfds, pfd[0] + 1);

	flags = fcntl(pfd[0], F_GETFL);
	if (flags == -1)
		errExit("fcntl-F_GETFL");

	flags |= O_NONBLOCK;

	if (fcntl(pfd[0], F_SETFL, flags) == -1)
		errExit("fcntl-F_SETFL");

	flags = fcntl(pfd[1], F_GETFL);
	if (flags == -1)
		errExit("fcntl-F_GETFL");

	flags |= O_NONBLOCK;

	if (fcntl(pfd[1], F_SETFL, flags) == -1)
		errExit("fcntl-F_SETFL");

	
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = handler;
	if (sigaction(SIGINT, &sa, NULL) == -1)
		errExit("sigaction");

	printf("Waiting for signal (press ctrl+c)...\n");

	//loop to handle select() restarts after signals
	for (;;)
	{
		FD_ZERO(&readfds);
		FD_SET(pfd[0], &readfds);

		//reset timeout before each select() call
		timeout.tv_sec = 10;
		timeout.tv_usec = 0;

		ready = select(nfds, &readfds, NULL, NULL, pto);
		if (ready == -1 && errno == EINTR)
			continue;

		if (ready == -1)
			errExit("select");

		if (ready == 0)
		{
			printf("Timeout occurred, no signal caught.\n");
			break;
		}

		//check for the arrival of a signal by inspecting readfds
		if (FD_ISSET(pfd[0], &readfds))
		{
			printf("A signal was caught\n");

			for (;;)
			{
				if (read(pfd[0], &ch, 1) == -1)
				{
					if (errno == EAGAIN)
						break;
					else
						errExit("read");
				}
				// Process the signal that was caught.
                		// Add signal-specific response code here.
                		// Perform any actions that should be taken 
				// in response to signal 
			}
		}
		// Check other file descriptors for readiness.
        	// Process any that select() marked as ready.
        	// Examine file descriptor sets returned by select() to see
           	//which other file descriptors are ready 
	}

	close(pfd[0]);
	close(pfd[1]);

	exit(EXIT_SUCCESS);
}


            





	





