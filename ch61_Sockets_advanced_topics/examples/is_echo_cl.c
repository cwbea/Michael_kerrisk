#include "inet_sockets.h"
#include "tlpi_hdr.h"
#include <unistd.h>
#include <stdio.h>

#define BUF_SIZE 100

int main(int argc, char *argv[])
{
	int sfd;
	ssize_t numRead;
	char buf[BUF_SIZE];

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s host\n", argv[0]);

	sfd = inetConnect(argv[1], "echo", SOCK_STREAM);
	if (sfd == -1)
		errExit("inetConnect");

	switch (fork())
	{
		case -1:
			errExit("fork");
			//C23 style to tell compiler of intentional fallthrough
			__attribute__((fallthrough));

		case 0:
			for (;;)
			{
				numRead = read(sfd, buf, BUF_SIZE);
				if (numRead <= 0)
					break;
				printf("%.*s", (int)numRead, buf);
			}

			exit(EXIT_SUCCESS);

		default:
			for (;;)
			{
				numRead = read(STDIN_FILENO, buf, BUF_SIZE);
				if (numRead <= 0)
					break;

				if (write(sfd, buf, numRead) != numRead)
					fatal("write() failed");
			}

			//close the writing half of the socket connection
			//this sends EOF to the server so it knows we are done sending
			//SHUT_WR: shutdown write operations (can still read)
			if (shutdown(sfd, SHUT_WR) == -1)
				errExit("shutdown");

			exit(EXIT_SUCCESS);
	}
}


