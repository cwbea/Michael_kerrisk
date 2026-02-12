#include "ex2_us_xfr.h"

#define BACKLOG 5

int main(void)
{
	struct sockaddr_un addr;
	int sfd, cfd;
	ssize_t numRead;
	char buf[BUF_SIZE];

	sfd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sfd == -1)
		errExit("socket");

	//setup abstract socket address structure
	//copy abstract socket name using memcpy instead of strncpy
	//strncpy stops at the first null byte
	//because of the null byte
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	memcpy(addr.sun_path, SV_SOCK_PATH, sizeof(SV_SOCK_PATH) - 1);

	//no remove() before binding, because abstract sockets don't exist
	//in filesystem

	if (bind(sfd, (struct sockaddr *) &addr, sizeof(struct sockaddr_un)) == -1)
		errExit("bind");

	if (listen(sfd, BACKLOG) == -1)
		errExit("listen");

	printf("Server listening on abstract socket: @us_xfr_abstract\n");

	//main server loop - handle clients iteratively
	for (;;)
	{
		//accept incoming connection on new socket 'cfd'
		cfd = accept(sfd, NULL, NULL);
		if (cfd == -1)
			errExit("accept");

		printf("Client connected.\n");

		//transfer data from client socket to stdout until EOF
		while ((numRead = read(cfd, buf, BUF_SIZE)) > 0)
		{
			if (write(STDOUT_FILENO, buf, numRead) != numRead)
				fatal("partial/failed write");
		}

		if (numRead == -1)
			errExit("read");

		if (close(cfd) == -1)
			errMsg("close");

		printf("Client disconnected.\n");
	}
}







