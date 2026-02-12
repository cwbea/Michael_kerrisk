#include <sys/socket.h>
#include <sys/un.h>
#include "ex3_seqnum_socket.h"

int main(int argc, char *argv[])
{
	int clientFd; 
	struct sockaddr_un serverAddr;
	struct request req;
	struct response resp;

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
		usageErr("%s [seq-len]\n", argv[0]);

	clientFd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (clientFd == -1)
		errExit("socket");

	memset(&serverAddr, 0, sizeof(struct sockaddr_un));
	serverAddr.sun_family = AF_UNIX;
	strncpy(serverAddr.sun_path, SERVER_SOCKET_PATH, sizeof(serverAddr.sun_path) - 1);

	//connect client socket to server
	if (connect(clientFd, (struct sockaddr *) &serverAddr, 
			sizeof(struct sockaddr_un)) == -1)
		errExit("connect");

	//construct request msg
	req.pid = getpid();
	req.seqLen = (argc > 1) ? getInt(argv[1], GN_GT_0, "seq-len") : 1;

	if (write(clientFd, &req, sizeof(struct request)) != sizeof(struct request))
		fatal("Can't write to server");

	if (read(clientFd, &resp, sizeof(struct response)) != sizeof(struct response))
		fatal("Can't read response from server");

	printf("%d\n", resp.seqNum);

	if (close(clientFd) == -1)
		errExit("close");

	exit(EXIT_SUCCESS);
}


