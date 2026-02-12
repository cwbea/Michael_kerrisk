#include "ex3_us_xfr.h"

int main()
{
	int sfd;
	ssize_t numRead;
	char buf[BUF_SIZE];

	//SIMPLIFIED: replace manual socket/connect with one call
	sfd = unixConnect(SV_SOCK_PATH, SOCK_STREAM);
	if (sfd == -1)
		errExit("unixConnect");

	while ((numRead = read(STDIN_FILENO, buf, BUF_SIZE)) > 0)
	{
		if (write(sfd, buf, numRead) != numRead)
			fatal("partial/failed write");
	}

	if (numRead == -1)
		errExit("read");

	exit(EXIT_SUCCESS);
}

