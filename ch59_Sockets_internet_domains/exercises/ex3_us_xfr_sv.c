#include "ex3_us_xfr.h"

#define BACKLOG 5

int main(void)
{
	int sfd, cfd;
	ssize_t numRead;
	char buf[BUF_SIZE];

	//SIMPLIFIED: replace manual socket/remove/bind/listen with one call
	sfd = unixListen(SV_SOCK_PATH, BACKLOG);
	if (sfd == -1)
		errExit("unixListen");

	for (;;)
	{
		cfd = accept(sfd, NULL, NULL);
		if (cfd == -1)
			errExit("accept");

		while ((numRead = read(cfd, buf, BUF_SIZE)) > 0)
		{
			if (write(STDOUT_FILENO, buf, numRead) != numRead)
				fatal("partial/failed write");
		}

		if (numRead == -1)
			errExit("read");

		if (close(cfd) == -1)
			errMsg("close");
	}
}
				


