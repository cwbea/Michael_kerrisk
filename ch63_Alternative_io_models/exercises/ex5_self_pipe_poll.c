#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <poll.h>
#include <fcntl.h>
#include <errno.h>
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

int main(void)
{
	struct pollfd fds[2];
	int ready;
	int flags;
	int timeout;
	struct sigaction sa;
	char ch;

	if (pipe(pfd) == -1)
		errExit("pipe");

	fds[0].fd = pfd[0];
	fds[0].events = POLLIN;
	fds[1].fd = STDIN_FILENO;
	fds[1].events = POLLIN;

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

	flags = fcntl(STDIN_FILENO, F_GETFL);
	if (flags == -1)
		errExit("fcntl-F_GETFL");

	flags |= O_NONBLOCK;

	if (fcntl(STDIN_FILENO, F_SETFL, flags) == -1)
		errExit("fcntl-F_SETFL");

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = handler;
	if (sigaction(SIGINT, &sa, NULL) == -1)
		errExit("sigaction");

	timeout = -1;  //infinite wait

	while ((ready = poll(fds, 2, timeout)) == -1 && errno == EINTR)
		continue;

	if (ready == -1)
		errExit("poll");

	if (fds[0].revents & POLLIN)
	{
		printf("read end of pipe is READABLE: %3d\n", ready);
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
		}
	}

	if (fds[1].revents & POLLIN)
	{
		printf("Terminal is READABLE: %3d\n", ready);
		while (read(STDIN_FILENO, &ch, 1) > 0)
			printf("Read character: %c\n", ch);
	}

	exit(EXIT_SUCCESS);
}





