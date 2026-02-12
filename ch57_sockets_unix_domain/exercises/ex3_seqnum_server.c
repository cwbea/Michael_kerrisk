#include <signal.h>
#include <sys/socket.h>
#include <sys/un.h>
#include "ex3_seqnum_socket.h"

int main(void)
{
	int serverFd, clientFd;	//server socket and ACCEPTED client socket
	struct sockaddr_un serverAddr;
	struct request req;
	struct response resp;
	int seqNum = 0;
	ssize_t numRead;

	//avoid EADDRINUSE error
	if (remove(SERVER_SOCKET_PATH) == -1 && errno != ENOENT)
		errExit("remove-%s", SERVER_SOCKET_PATH);

	serverFd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (serverFd == -1)
		errExit("socket");

	memset(&serverAddr, 0, sizeof(struct sockaddr_un));
	serverAddr.sun_family = AF_UNIX;
	strncpy(serverAddr.sun_path, SERVER_SOCKET_PATH, sizeof(serverAddr.sun_path) - 1);

	if (bind(serverFd, (struct sockaddr *) &serverAddr, 
				sizeof(struct sockaddr_un)) == -1)
		errExit("bind");

	if (listen(serverFd, BACKLOG) == -1)
		errExit("listen");

	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
		errExit("signal");

	for (;;)
	{
		clientFd = accept(serverFd, NULL, NULL);
		if (clientFd == -1)
		{
			errMsg("accept"); //log error but continue serving
			continue;
		}

		numRead = read(clientFd, &req, sizeof(struct request));
		if (numRead != sizeof(struct request))
		{
			fprintf(stderr, "Error reading request; discarding client\n");
			close(clientFd);
			continue;
		}

		//prepare response with current sequence number
		resp.seqNum = seqNum;

		if (write(clientFd, &resp, sizeof(struct response)) != 
				sizeof(struct response))
		{
			fprintf(stderr, "Error writing response to client\n");
		}

		if (close(clientFd) == -1)
			errMsg("close");

		seqNum += req.seqLen;
	}

	//never reached, but good practice
	exit(EXIT_SUCCESS);
}


