#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void printSigMask(const char *msg)
{
	sigset_t currentMask;

	if (msg != NULL)
		printf("%s", msg);

	if (sigprocmask(SIG_BLOCK, NULL, &currentMask) == -1)
	{
		perror("sigprocmask");
		return;
	}

	if (sigismember(&currentMask, SIGINT))
		printf("SIGINT is currently blocked\n");
	else
		printf("SIGINT is not blocked\n");
}

int main(void)
{
	sigset_t blockSet;
	sigset_t prevMask;

	if (sigemptyset(&blockSet) == -1)
	{
		perror("sigemptyset");
		exit(EXIT_FAILURE);
	}

	if (sigaddset(&blockSet, SIGINT) == -1)
	{
		perror("sigaddset");
		exit(EXIT_FAILURE);
	}

	if (sigprocmask(SIG_BLOCK, &blockSet, &prevMask) == -1)
	{
		perror("sigprocmask - block");
		exit(EXIT_FAILURE);
	}

	printSigMask("After blocking SIGINT: ");

	printf("Critical section: try pressing Ctrl+C now (it will be ignored)...\n");
	sleep(5);

	if (sigprocmask(SIG_SETMASK, &prevMask, NULL) == -1)
	{
		perror("sigprocmask - restore");
		exit(EXIT_FAILURE);
	}

	printSigMask("After restoring old mask: ");

	printf("Now Ctrl+C will terminate the program normally.\n");

	while (1)
		pause();

	return 0;
}




