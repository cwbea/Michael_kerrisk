#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "pty_fork.h"
#include "pty_master_open.h"
#include "tlpi_hdr.h"

#define PORT 8888
#define BACKLOG 5
#define BUF_SIZE 1024

void sigchldHandler(int sig)
{
	(void) sig;

	int savedErrno = errno;

	while (waitpid(-1, NULL, WNOHANG) > 0)
		continue;

	errno = savedErrno;
}

//handle individual client connection in child process
void handleClient(int sockFd)
{
	int masterFd;
	pid_t childPid;
	char buf[BUF_SIZE];
	ssize_t numRead;
	fd_set readfds;
	int maxfd;

	childPid = ptyFork(&masterFd, NULL, 0, NULL, NULL);

	if (childPid == -1)
	{
		perror("ptyFork");
		exit(EXIT_FAILURE);
	}

	if (childPid == 0)
	{
		execlp("login", "login", (char *) NULL);
		perror("execlp login");
		exit(EXIT_FAILURE);
	}

	//parent of ptyFork continues here with relay
	
	maxfd = (sockFd > masterFd) ? sockFd : masterFd;

	for (;;)
	{
		FD_ZERO(&readfds);
		FD_SET(sockFd, &readfds);
		FD_SET(masterFd, &readfds);

		if (select(maxfd + 1, &readfds, NULL, NULL, NULL) == -1)
		{
			if (errno == EINTR)
				continue;
			perror("select");
			break;
		}

		if (FD_ISSET(sockFd, &readfds))
		{
			numRead = read(sockFd, buf, BUF_SIZE);

			if (numRead <= 0)
				break;

			if (write(masterFd, buf, numRead) != numRead)
			{
				perror("write to pty");
				break;
			}
		}

		if (FD_ISSET(masterFd, &readfds))
		{
			numRead = read(masterFd, buf, BUF_SIZE);

			if (numRead <= 0)
				break;

			if (write(sockFd, buf, numRead) != numRead)
			{
				perror("write to socket");
				break;
			}
		}
	}

	close(masterFd);
	close(sockFd);
	exit(EXIT_SUCCESS);
}

int main(void)
{
	int listenFd, connFd;
	struct sockaddr_in servAddr;
	struct sigaction sa;
	int optval = 1;

	listenFd = socket(AF_INET, SOCK_STREAM, 0);

	if (listenFd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	if (setsockopt(listenFd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1)
	{
		perror("setsockopt");
		exit(EXIT_FAILURE);
	}

	memset(&servAddr, 0, sizeof(servAddr));
	servAddr.sin_family = AF_INET;
	servAddr.sin_addr.s_addr = INADDR_ANY;
	servAddr.sin_port = htons(PORT);

	if (bind(listenFd, (struct sockaddr *) &servAddr, sizeof(servAddr)) == -1)
	{
		perror("bind");
		exit(EXIT_FAILURE);
	}

	if (listen(listenFd, BACKLOG) == -1)
	{
		perror("listen");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sigchldHandler;

	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	printf("Remote login server listening on port %d\n", PORT);

	//main server loop accepts client connections 
	for (;;)
	{
		connFd = accept(listenFd, NULL, NULL);
		if (connFd == -1)
		{
			if (errno == EINTR)
				continue;
			perror("accept");
			continue;
		}

		printf("New client connected\n");

		//fork child process to handle client
		switch (fork())
		{
			case -1:
				perror("fork");
				close(connFd);
				break;

			case 0:
				close(listenFd);
				handleClient(connFd);
				break;

			default:
				close(connFd);
				break;
		}
	}
}







	
	





