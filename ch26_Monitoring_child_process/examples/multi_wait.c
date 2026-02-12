#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <time.h>

char *currTime(void)
{
	static char buf[100];
	time_t t = time(NULL);
	struct tm *tm_info = localtime(&t);
	strftime(buf, sizeof(buf), "%H:%M:%S", tm_info);
	return buf;
}


int main(int argc, char *argv[])
{
	int numDead;
	pid_t childPid;
	int j;

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
	{
		fprintf(stderr, "Usage: %s sleep-time...\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	setbuf(stdout, NULL);

	for (j = 1; j < argc; j++)
	{
		switch (fork())
		{
			case -1:
				perror("fork");
				exit(EXIT_FAILURE);

			case 0:
				printf("[%s] child %d started with PID %ld, sleeping %s seconds\n",
						currTime(), j, (long) getpid(), argv[j]);

				sleep(atoi(argv[j]));
				_exit(EXIT_SUCCESS);

			default:
				break;
		}
	}

	numDead = 0;


	for (;;)
	{
		childPid = wait(NULL);

		if (childPid == -1)
		{
			if (errno == ECHILD)
			{
				printf("No more children - bye!\n");
				exit(EXIT_SUCCESS);
			}
			else
			{
				perror("wait");
				exit(EXIT_FAILURE);
			}
		}

		numDead++;

		printf("[%s] wait() returned child PID %ld (numDead=%d)\n",
				currTime(), (long) childPid, numDead);
	}
}






