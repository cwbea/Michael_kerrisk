#include "ex2_us_xfr.h"

int main(int argc, char *argv[])
{
	(void) argc;
	(void) argv;

	struct sockaddr_un addr; 	//server address structure
	int sfd;
	ssize_t numRead;
	char buf[BUF_SIZE];

	sfd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sfd == -1)
		errExit("socket");

	//construct server's abstract address
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;

	//use memcpy to copy abstract socket name (includes \0)
	memcpy(addr.sun_path, SV_SOCK_PATH, sizeof(SV_SOCK_PATH) - 1);

	if (connect(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1)
		errExit("connect");

	//NOTE: No bind for client-  client  don't need a specific address
	//kernel assigns temporary abstract address automatically

	printf("Connected to server on abstract socket @us_xfr_abstract\n");

	//read from stdin to socket send data to server
	while ((numRead = read(STDIN_FILENO, buf, BUF_SIZE)) > 0)
	{
		//send data to server
		if (write(sfd, buf, numRead) != numRead)
			fatal("partial/failed write");
	}

	if (numRead == -1)
		errExit("read");

	printf("Data sent. Closing connection.\n");

	exit(EXIT_SUCCESS);
}
