#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>
#include <unistd.h>

static void tstpHandler(int sig)
{
	(void) sig;

	sigset_t tstpMask, prevMask;
	int savedErrno;
	struct sigaction sa;

	savedErrno = errno;

	printf("Caught SIGTSTP\n");

	if (signal(SIGTSTP, SIG_DFL) == SIG_ERR)
	{
		perror("signal");
		exit(EXIT_FAILURE);
	}

	raise(SIGTSTP);

	sigemptyset(&tstpMask);
	sigaddset(&tstpMask, SIGTSTP);
	if (sigprocmask(SIG_UNBLOCK, &tstpMask, &prevMask) == -1)
	{
		perror("sigprocmask (unblock)");
		exit(EXIT_FAILURE);
	}

	//process suspended , continues aftr "fg"
	
	if (sigprocmask(SIG_SETMASK, &prevMask, NULL) == -1)
	{
		perror("sigprocmask (restore)");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = tstpHandler;

	if (sigaction(SIGTSTP, &sa, NULL) == -1)
	{
		perror("sigaction (reinstall)");
		exit(EXIT_FAILURE);
	}

	printf("Exiting SIGTSTP handler\n");

	errno = savedErrno;
}

int main(void)
{
	struct sigaction sa;

	if (sigaction(SIGTSTP, NULL, &sa) == -1)
	{
		perror("sigaction (check)");
		exit(EXIT_FAILURE);
	}

	if (sa.sa_handler != SIG_IGN)
	{
		sigemptyset(&sa.sa_mask);
		sa.sa_flags = SA_RESTART;
		sa.sa_handler = tstpHandler;

		if (sigaction(SIGTSTP, &sa, NULL) == -1)
		{
			perror("sigaction (install)");
			exit(EXIT_FAILURE);
		}
	}

	for (;;)
	{
		pause();
		printf("Main\n");
	}

	return 0;
}


	



