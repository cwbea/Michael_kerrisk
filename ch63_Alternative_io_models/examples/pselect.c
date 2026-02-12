#include <sys/time.h>
#include <sys/select.h>
#include <signal.h>
#include "tlpi_hdr.h"

static volatile sig_atomic_t gotSig = 0;

static void handler(int sig, siginfo_t *siginfo, void *context)
{
	(void) sig;
	(void) siginfo;
	(void) context;

	gotSig = 1;
}

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s {timeout | -} fd-num[rw]...\n", progName);
	fprintf(stderr, " - means infinite timeout; \n");
	fprintf(stderr, " r = monitor for read\n");
	fprintf(stderr, " w = monitor for write\n");
	fprintf(stderr, " e.g.: %s - 0rw 1w\n", progName);
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	fd_set readfds, writefds;
	fd_set saved_readfds, saved_writefds;
	int ready, nfds, fd, numRead, j;
	struct timespec timeout;
	struct timespec saved_timeout;
	struct timespec *pto;
	char buf[10];
	sigset_t emptyset;
	sigset_t blockset;
	struct sigaction sa;

	sigemptyset(&blockset);
	sigaddset(&blockset, SIGUSR1);
	if (sigprocmask(SIG_BLOCK, &blockset, NULL) == -1)
		errExit("sigprocmask");

	sa.sa_sigaction = handler;
	//other signals aren't blocked while handler is running
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART | SA_SIGINFO;
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		errExit("sigaction");

	//this unblocks SIGUSR1 atomically during pselect() call
	sigemptyset(&emptyset);

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usageError(argv[0]);

	if (strcmp(argv[1], "-") == 0)
	{
		pto = NULL;
	}
	else
	{
		pto = &timeout;
		timeout.tv_sec = getLong(argv[1], 0, "timeout");
		timeout.tv_nsec = 0;
	}

	nfds = 0;
	FD_ZERO(&readfds);
	FD_ZERO(&writefds);

	for (j = 2; j < argc; j++)
	{
		numRead = sscanf(argv[j], "%d%2[rw]", &fd, buf);
		if (numRead != 2)
			usageError(argv[0]);

		if (fd >= FD_SETSIZE)
			cmdLineErr("file descriptor exceeds limit (%d)\n", FD_SETSIZE);

		if (fd >= nfds)
			nfds = fd + 1;

		if (strchr(buf, 'r') != NULL)
			FD_SET(fd, &readfds);

		if (strchr(buf, 'w') != NULL)
			FD_SET(fd, &writefds);
	}

	saved_readfds = readfds;
	saved_writefds = writefds;

	if (pto != NULL)
		saved_timeout = timeout;

	//infinite loop is to handle EINTR from signal delivery
	while (1)
	{
		readfds = saved_readfds;
		writefds = saved_writefds;

		if (pto != NULL)
			timeout = saved_timeout;

		//emptyset unblocks SIGUSR1 during this call
		ready = pselect(nfds, &readfds, &writefds, NULL, pto, &emptyset);
		
		if (ready == -1)
		{
			if (errno == EINTR)
			{
				printf("pselect() interrupted by signal, retrying...\n");

				if (gotSig)
				{
					printf("Caught SIGUSR1 signal!\n");
					//reset signal flag for next iteration
					gotSig = 0;
				}

				continue;
			}
			
			else if (errno == EBADF)
			{
				errExit("pselect");
			}
		}

		break;
	}

	if (ready == 0)
	{
		printf("pselect(0 timed out - no file descriptors ready\n");
		printf("All file descriptors set are empty.\n");
		exit(EXIT_SUCCESS);
	}

	printf("ready = %d\n", ready);


	for (fd = 0; fd < nfds; fd++)
		printf("%d: %s%s\n", fd,
			FD_ISSET(fd, &readfds) ? "r" : "",
			FD_ISSET(fd, &writefds) ? "w" : "");

	if (pto != NULL)
		//pselect() doesn't modify timeout unlike select()
		printf("timeout after pselect: %ld. %03ld\n",
			(long)timeout.tv_sec, (long)timeout.tv_nsec / 1000000);

	exit(EXIT_SUCCESS);
}








	
