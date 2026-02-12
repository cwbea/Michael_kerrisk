#include "us_xfr.h"


int main(/*int argc, char *argv[]*/)
{
	struct sockaddr_un addr;
	int sfd;	//client socket
	ssize_t numRead;
	char buf[BUF_SIZE];

	sfd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sfd == -1)
		errExit("socket");

	//construct server address and connect to the SERVER
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SV_SOCK_PATH, sizeof(addr.sun_path) - 1);
	addr.sun_path[sizeof(addr.sun_path) - 1] = '\0';

	if (connect(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1)
		errExit("connect");

	printf("Client connected to server at %s\n", SV_SOCK_PATH);
	printf("Type your message (Ctrl+D to end):\n\n");

	//loop from stdin and write to socket
	while ((numRead = read(STDIN_FILENO, buf, BUF_SIZE)) > 0)
	{
		//send the data to the server through the socket
		if (write(sfd, buf, numRead) != numRead)
			fatal("partial/failed write");

		printf("  Sent %ld bytes to server\n", (long) numRead);
	}

	if (numRead == -1)
		errExit("read");

	if (close(sfd) == -1)
		errExit("close");

	printf("Socket closed\n");
	printf("Client terminated successfully!\n");

	exit(EXIT_SUCCESS);
}




