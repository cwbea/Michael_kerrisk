#include <signal.h>
#include <syslog.h>
#include <sys/wait.h>
#include <unistd.h>
#include "become_daemon.h"
#include "inet_sockets.h"
#include "tlpi_hdr.h"

#define SERVICE "echo"
#define BUF_SIZE 4096
#define MAX_CHILDREN 100

static volatile sig_atomic_t activeChildren = 0;
static volatile sig_atomic_t terminate = 0;

static void grimReaper(int sig)
{
	(void)sig;

	int savedErrno;
	savedErrno = errno;

	while (waitpid(-1, NULL, WNOHANG) > 0)
	{
		if (activeChildren > 0)
			activeChildren--;
		continue;
	}

	errno = savedErrno;
}

static void sigTermHandler(int sig)
{
	(void)sig;
	
	terminate = 1;
}

static void handleRequest(int cfd)
{
	char buf[BUF_SIZE];
	ssize_t numRead;

	while ((numRead = read(cfd, buf, BUF_SIZE)) > 0)
	{
		if (write(cfd, buf, numRead) != numRead)
		{
			syslog(LOG_ERR, "write() failed: %s", strerror(errno));
			_exit(EXIT_FAILURE);
		}
	}

	if (numRead == -1)
	{
		syslog(LOG_ERR, "Error from read(): %s", strerror(errno));
		_exit(EXIT_FAILURE);
	}
}

int main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;
	int lfd, cfd;
	struct sigaction sa, saTerm;
	sigset_t mask, oldMask;

	if (becomeDaemon(0) == -1)
		errExit("becomeDaemon");

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = grimReaper;
	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		syslog(LOG_ERR, "Error from sigaction(): %s", strerror(errno));
		exit(EXIT_FAILURE);
	}

	
	sigemptyset(&saTerm.sa_mask);
	saTerm.sa_flags = 0; //no SA_RESTART so it interrupts accept()
	saTerm.sa_handler = sigTermHandler;
	if (sigaction(SIGTERM, &saTerm, NULL) == -1)
	{
		syslog(LOG_ERR, "sigaction(SIGTERM) failed: %s", strerror(errno));
		exit(EXIT_FAILURE);
	}
	
	sigemptyset(&mask);
	sigaddset(&mask, SIGCHLD);
	if (sigprocmask(SIG_BLOCK, &mask, &oldMask) == -1)
		errExit("sigprocmask");

	lfd = inetListen(SERVICE, 10, NULL);
	if (lfd == -1)
	{
		syslog(LOG_ERR, "Could not create server socket (%s)", strerror(errno));
		exit(EXIT_FAILURE);
	}

	syslog(LOG_ERR, "Echo server started, Listening on service %s", SERVICE);

	for (;;)
	{
		if (terminate)
		{
			syslog(LOG_INFO, "Shutdown signal received, stopped accept loop");
			break;
		}

		if (activeChildren >= MAX_CHILDREN)
		{
			syslog(LOG_WARNING, "Maximum children (%d) reached, pausing accept",
				       	MAX_CHILDREN);

			sigsuspend(&oldMask);

			continue;
		}

		cfd = accept(lfd, NULL, NULL);
		if (cfd == -1)
		{
			if (errno == EINTR)
			{
				continue;
			}

			syslog(LOG_ERR, "Failure in accept(): %s", strerror(errno));
			continue;
		}

		switch(fork())
		{
			case -1:
				syslog(LOG_ERR, "Can't create child (%s)", strerror(errno));
				close(cfd);
				break;

			case 0:
				close(lfd);
				handleRequest(cfd);
				_exit(EXIT_SUCCESS);

			default:
				activeChildren++;
				close(cfd);
				break;
		}
	}

	close(lfd);
	syslog(LOG_INFO, "Closed listening socket, waiting for %d children to finish",
			activeChildren);

	while (activeChildren > 0)
	{
		sigsuspend(&oldMask);
	}

	syslog(LOG_INFO, "All active children terminated, server shutting down gracefully");
	
	return 0;
}

			





