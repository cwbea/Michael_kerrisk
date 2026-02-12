#include <signal.h>
#include <libgen.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define CMD_SIZE 200

volatile sig_atomic_t childExited = 0;

static void handler(int sig)
{
	childExited = 1;
}

int main(int argc, char *argv[])
{
	char cmd[CMD_SIZE];
	pid_t childPid;

	setbuf(stdout, NULL);

	printf("Parent PID=%ld\n", (long)getpid());

	struct sigaction sa;
	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	switch (childPid = fork())
	{
		case -1:
			perror("fork");
			exit(EXIT_FAILURE);

		case 0:
			printf("Child (PID=%ld) exiting\n", (long)getpid());
			kill(getppid(), SIGUSR1);
			_exit(EXIT_SUCCESS);

		default:
			while (!childExited)
				pause();

			snprintf(cmd, CMD_SIZE, "ps | grep %s", basename(argv[0]));
			cmd[CMD_SIZE - 1] = '\0';
			system(cmd);

			if (kill(childPid, SIGKILL) == -1)
				perror("kill");

			sleep(3);
			printf("After sending SIGKILL to zombie (PID=%ld):\n", (long)childPid);
			system(cmd);

			exit(EXIT_SUCCESS);
	}
}

