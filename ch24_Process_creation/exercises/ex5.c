#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

#define SYNC_SIG SIGUSR1
#define SYNC2_SIG SIGUSR2

static void handler(int sig)
{
	//Empty handler - it's only job is to interrupt sigsuspend
	
}

int main(void)
{
	pid_t childPid;
	sigset_t blockMask;
	sigset_t origMask;
	sigset_t emptyMask;
	struct sigaction sa;

	setbuf(stdout, NULL);

	sigemptyset(&blockMask);

	sigaddset(&blockMask, SYNC_SIG);
	sigaddset(&blockMask, SYNC2_SIG);

	if (sigprocmask(SIG_BLOCK, &blockMask, &origMask) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = handler;

	if (sigaction(SYNC_SIG, &sa, NULL) == -1)
	{
		perror("sigaction for SYNC_SIG");
		exit(EXIT_FAILURE);
	}

	if (sigaction(SYNC2_SIG, &sa, NULL) == -1)
	{
		perror("sigaction for SYNC2_SIG");
		exit(EXIT_FAILURE);
	}


	switch (childPid = fork())
	{
		case -1:
			perror("fork");
			exit(EXIT_FAILURE);

		case 0:
			printf("Child (%ld): started doing some work...\n", (long)getpid());
			sleep(2);

			printf("Child (%ld): signaling parent (SIGUSR1)\n", (long)getpid());
			if (kill(getpid(), SYNC_SIG) == -1)
			{
				perror("kill to parent");
				exit(EXIT_FAILURE);
			}

			printf("Child (%ld): waiting for parent's signal (SIGUSR2)\n",
					(long)getpid());
			
			sigemptyset(&emptyMask);
			if (sigsuspend(&emptyMask) == -1 && errno != EINTR)
			{
				perror("sigsuspend (child)");
				exit(EXIT_FAILURE);
			}

			printf("Child (%ld): received parent's signal, continuing work...\n",
					(long)getpid());

			_exit(EXIT_SUCCESS);


		default:
			printf("Parent (%ld): waiting for child's signal (SIGUSR1)\n",
					(long)getpid());

			sigemptyset(&emptyMask);
			if (sigsuspend(&emptyMask) == -1 && errno != EINTR)
			{
				perror("sigsuspend (parent)");
				exit(EXIT_FAILURE);
			}

			printf("Parent (%ld): got child's signal, doing some work...\n",
					(long)getpid());

			sleep(2);

			printf("Parent (%ld): signalling child (SIGUSR2)\n", (long)getpid());
			if (kill(childPid, SYNC2_SIG) == -1)
			{
				perror("kill to child");
				exit(EXIT_FAILURE);
			}

			if (sigprocmask(SIG_SETMASK, &origMask, NULL) == -1)
			{
				perror("sigprocmask restore");
				exit(EXIT_FAILURE);
			}

			exit(EXIT_SUCCESS);
	}
}




				


