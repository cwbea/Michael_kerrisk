#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void sigchld_handler(int sig)
{
	printf("SIGCHLD hander called (signal %d)\n", sig);
}

int main(void)
{
	pid_t pid;
	struct sigaction sa;
	sigset_t mask, oldmask;
	int status;

	//install signal handler
	sa.sa_handler = sigchld_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	//Block SIGCHLD before forking
	sigemptyset(&mask);
	sigaddset(&mask, SIGCHLD);
	if (sigprocmask(SIG_BLOCK, &mask, &oldmask) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	//fork a child
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		printf("Child: PID=%d, exiting now\n", getpid());
		_exit(0);
	}
	else
	{
		sleep(1);
		printf("Parent: waiting for child...\n");

		//collect child's exit status
		if (wait(&status) == -1)
		{
			perror("wait");
			exit(EXIT_FAILURE);
		}

		printf("Parent: collected child's status = %d\n", WEXITSTATUS(status));

		//unblock SIGCHLD
		if (sigprocmask(SIG_SETMASK, &oldmask, NULL) == -1)
		{
			perror("sigprocmask unblock");
			exit(EXIT_FAILURE);
		}

		printf("Parent: unblocked SIGCHLD\n");

		sleep(2);
		printf("Parent: finished, exiting\n");
	}

	return 0;
}

