#define _DEFAULT_SOURCE

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

void usageErr(const char *msg)
{
	fprintf(stderr, "Usage: %s\n", msg);
	exit(EXIT_FAILURE);
}

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	if (argc > 2 || (argc > 1 && strcmp(argv[1], "--help") == 0))
		usageErr("prog [file]");

	if (acct(argv[1]) == -1)
		errExit("acct");

	printf("Process accounting %s\n",
			(argv[1] == NULL) ? "disabled" : "enabled");

	exit(EXIT_SUCCESS);
}
