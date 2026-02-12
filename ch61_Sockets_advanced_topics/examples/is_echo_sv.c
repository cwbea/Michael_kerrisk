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
static volatile sig_atomic_t terminate = 0; //for graceful shutdown

//SIGCHLD handler
static void grimReaper(int sig)
{
	(void)sig;

	int savedErrno;
	savedErrno = errno;

	//reap all terminated child processes without blocking
	//returns child PID on success, 0 if no child ready, -1 on error
	while (waitpid(-1, NULL, WNOHANG) > 0)
	{
		if (activeChildren > 0)
			activeChildren--;
		continue;
	}

	errno = savedErrno;
}

//SIGTERM handler: request shutdown
static void sigTermHandler(int sig)
{
	(void)sig;
	//signal main loop to stop accepting connections
	terminate = 1;
}


//handle individual client connection by echoing all received data
static void handleRequest(int cfd)
{
	char buf[BUF_SIZE];
	ssize_t numRead;

	while ((numRead = read(cfd, buf, BUF_SIZE)) > 0)
	{
		if (write(cfd, buf, numRead) != numRead)
		{
			syslog(LOG_ERR, "write() failed: %s", strerror(errno));
			//_exit() used to avoid flushing parent's stdio buffers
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

	int lfd;
	int cfd;
	struct sigaction sa, saTerm;
	sigset_t mask, oldMask;

	if (becomeDaemon(0) == -1)
		errExit("becomeDaemon");


	//setup SIGCHLD handler to reap zombie child processes
	sigemptyset(&sa.sa_mask);
	//automatically restart interrupted system calls
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = grimReaper;
	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		syslog(LOG_ERR, "Error from sigaction(): %s", strerror(errno));
		exit(EXIT_FAILURE);
	}

	//setup SIGTERM handler for graceful shutdown
	sigemptyset(&saTerm.sa_mask);
	saTerm.sa_flags = 0;
	saTerm.sa_handler = sigTermHandler;
	if (sigaction(SIGTERM, &saTerm, NULL) == -1)
	{
		syslog(LOG_ERR, "sigaction(SIGTERM) failed: %s", strerror(errno));
		exit(EXIT_FAILURE);
	}

	//block SIGCHLD and SIGTERM temporarily for sigsuspend() usage
	//this prevents race conditons in the main loop
	sigemptyset(&mask);
	sigaddset(&mask, SIGCHLD);
	sigaddset(&mask, SIGTERM);
	if (sigprocmask(SIG_BLOCK, &mask, &oldMask) == -1)
		errExit("sigprocmask");

	//create and bind listening socket on the "echo" service port
	lfd = inetListen(SERVICE, 10, NULL);
	if (lfd == -1)
	{
		syslog(LOG_ERR, "Could not create server socket (%s)", strerror(errno));
		exit(EXIT_FAILURE);
	}

	syslog(LOG_ERR, "Echo server started, listening on service %s", SERVICE);

	//infinite loop to accept and handle client connections
	for (;;)
	{
		//check if graceful shutdown was requested
		if (terminate)
		{
			syslog(LOG_INFO, "Shutdown signal received, stopped accept loop");
			break;
		}

		//check if we've reached the max child process limit
		if (activeChildren >= MAX_CHILDREN)
		{
			syslog(LOG_WARNING, "Maximum children (%d) reached, " 
					     "pausing accept", MAX_CHILDREN);

			//wait for SIGCHLD (child termination) or SIGTERM (shutdown request)
			//temporarily restores oldMask, waits for signal, then re-blocks
			sigsuspend(&oldMask);

			//after sigsuspend returns, check terminate flag or child count
			//skip to next iteration to check limit again
			continue;
		}

		//accept incoming connection from client
		//blocks until a client connects (unless interrupted by a signal)
		cfd = accept(lfd, NULL, NULL);
		if (cfd == -1)
		{
			if (errno == EINTR)
			{
				//if interrupted by signal, check if it was terminate 
				//signal,continue to top of loop to check terminate flag
				continue;
			}

			syslog(LOG_ERR, "Failure in accept(): %s", strerror(errno));

			//continue to next iteration instead of exiting,
			//this makes the server more resilient to transient errors
			continue;
		}

		//fork a child process to handle this client connection
		switch (fork())
		{
			case -1:
				syslog(LOG_ERR, "Can't create child (%s)", strerror(errno));
				//close the client socket since we can't handle it
				close(cfd);
				//break to continue with next client (don't exit server)
				//fork failure may be temporary (e.g resource exhaustion)
				break;

			case 0:
				
				close(lfd);
				handleRequest(cfd);
				//use _exit() to avoid flushing parent's stdio buffers
				_exit(EXIT_SUCCESS);

			default:
				activeChildren++;
				close(cfd);
				//break to continue main loop and accept next connection
				break;
		}
	}

	//graceful shutdown:close listening socket 
	//to stop accepting new connections
	close(lfd);
	syslog(LOG_INFO, "Closed listening socket, waiting for %d children to finish",
			activeChildren);

	//wait for all active children to complete their work
	while (activeChildren > 0)
	{
		//suspend execution until SIGCHLD is received
		//efficiently waits for children without buy waiting
		sigsuspend(&oldMask);
		
		//grimReaper handler will decrement activeChildren as children exit
	}

	syslog(LOG_INFO, "All children terminated, server shutting down gracefully");

	return 0;
}





