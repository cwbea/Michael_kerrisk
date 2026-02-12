#include <sys/select.h>
#include <netinet/in.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "id_echo.h"

static void usage(const char *progName)
{
	fprintf(stderr, "Usage: %s <host> -t | -u <msg>...\n", progName);
	fprintf(stderr, " -t Use TCP protocol\n");
	fprintf(stderr, " -u Use UDP protocol\n");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	int sfd;
	int j;
	size_t len;
	ssize_t numRead;
	char buf[BUF_SIZE];
	int useTcp;

	if (argc < 4)
		usage(argv[0]);

	if (strcmp(argv[2], "-t") == 0)
	{
		useTcp = 1;
	}
	else if (strcmp(argv[2], "-u") == 0)
	{
		useTcp = 0;
	}
	else
	{
		usage(argv[0]);
	}

	sfd = inetConnect(argv[1], SERVICE, useTcp ? SOCK_STREAM : SOCK_DGRAM);
	if (sfd == -1)
		fatal("Could not connect to server socket");

	for (j = 3; j < argc; j++)
	{
		len = strlen(argv[j]);

		if (write(sfd, argv[j], len) != (ssize_t) len)
			fatal("partial/failed write");

		numRead = read(sfd, buf, BUF_SIZE);
		if (numRead == -1)
			errExit("read");

		printf("[%ld bytes] %.*s\n", (long) numRead, (int) numRead, buf);
	}

	if (close(sfd) == -1)
		errExit("close");

	exit(EXIT_SUCCESS);
}



