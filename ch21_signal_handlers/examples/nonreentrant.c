#define _XOPEN_SOURCE 600

#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <crypt.h>

static char *secondString;
static int signalsHandled = 0;

static void handler(int sig)
{
	(void)sig;
	crypt(secondString, "xx");
	signalsHandled++;
}

int main(int argc, char *argv[])
{
	char *copyOfFirstEncrypted;
	int callNumber;
	int mismatchesFound;
	struct sigaction sa;

	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s str1 str2\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	secondString = argv[2];
	
	copyOfFirstEncrypted = strdup(crypt(argv[1], "xx"));
	if (copyOfFirstEncrypted == NULL)
	{
		perror("strdup");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = handler;

	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	for (callNumber = 1, mismatchesFound = 0; ; callNumber++)
	{
		if (strcmp(crypt(argv[1], "xx"), copyOfFirstEncrypted) != 0)
		{
			mismatchesFound++;

			printf("Mismatch on call %d (mismatch=%d handled=%d)\n",
					callNumber, mismatchesFound,
					signalsHandled);
		}
	}

	exit(EXIT_SUCCESS);
}
	

