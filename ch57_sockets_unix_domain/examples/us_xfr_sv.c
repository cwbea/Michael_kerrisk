#include "us_xfr.h"

#define BACKLOG 5	//max pending connections in queue

int main(void)
{
	struct sockaddr_un addr;
	int sfd;
	int cfd;	//socket for communicating with one connected client
	ssize_t numRead;
	char buf[BUF_SIZE];

	//create the UNIX domain socket
	sfd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sfd == -1)
		errExit("socket");

	//remove any pre-existing socket file
	if (remove(SV_SOCK_PATH) == -1 && errno != ENOENT)
		errExit("remove-%s", SV_SOCK_PATH);

	//initialize the socket address structure
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SV_SOCK_PATH, sizeof(addr.sun_path) - 1);
	addr.sun_path[sizeof(addr.sun_path) - 1] = '\0';

	if (bind(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1)
		errExit("bind");

	printf("Socket bound to %s\n", SV_SOCK_PATH);

	//mark socket as passive (ready to accept connections)
	if (listen(sfd, BACKLOG) == -1)
		errExit("listen");

	printf("	Server listening for connections (backlog=%d)\n", BACKLOG);
	printf("	Server is ready and waiting for clients....\n");

	//accept and handle client connections in an infinite loop
	//infinite loop - handle clients iteratively (one at a time)
	for (;;)
	{
		//accepts a connection from the queue
		//this BLOCKS until a client connects
		cfd = accept(sfd, NULL, NULL);
		if (cfd == -1)
			errExit("accept");

		printf("Client connected! (fd=%d)\n", cfd);

		//transfer data from client socket to stdout until EOF
		while ((numRead = read(cfd, buf, BUF_SIZE)) > 0)
		{
			printf("	Received %ld bytes\n", (long) numRead);

			if (write(STDOUT_FILENO, buf, numRead) != numRead)
				fatal("partial/failed write");
		}

		if (numRead == -1)
			errExit("read");

		printf("Client disconnected (EOF received)\n\n");

		if (close(cfd) == -1)
			errMsg("close");
	}


	return 0;  //never executes 
}



