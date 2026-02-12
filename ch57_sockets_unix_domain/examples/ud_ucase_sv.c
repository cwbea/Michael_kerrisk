#include "ud_ucase.h"
#include <ctype.h>
#include <signal.h>

static int sfd = -1;

void cleanup(int sig)
{
	(void) sig;

	if (sfd == -1)
		close(sfd);
	remove(SV_SOCK_PATH);
	printf("\nServer shut down gracefully\n");
	exit(EXIT_SUCCESS);
}

int main(void)
{
	struct sockaddr_un svaddr, claddr;
	int j; 
	ssize_t numBytes;
	socklen_t len;
	char buf[BUF_SIZE];

	//set up signal handlers for graceful shutdown
	signal(SIGINT, cleanup);
	signal(SIGTERM, cleanup);

	//create a UNIX domain DATAGRAM socket
	sfd = socket(AF_UNIX, SOCK_DGRAM, 0);
	if (sfd == -1)
		errExit("socket");

	//remove pre-existing socket file (if it exists)
	if (remove(SV_SOCK_PATH) == -1 && errno != ENOENT)
		errExit("remove-%s", SV_SOCK_PATH);

	//initialize server address structure
	memset(&svaddr, 0, sizeof(struct sockaddr_un));
	svaddr.sun_family = AF_UNIX;
	strncpy(svaddr.sun_path, SV_SOCK_PATH, sizeof(svaddr.sun_path) - 1);
	svaddr.sun_path[sizeof(svaddr.sun_path) - 1] = '\0';

	//bind socket to the well-known address
	if (bind(sfd, (struct sockaddr *) &svaddr, sizeof(struct sockaddr_un)) == -1)
		errExit("bind");

	printf("Server bound to %s\n", SV_SOCK_PATH);
	printf("Server ready and waiting for datagrams...\n");
	
	//receive datagram from client
	//infinite loop to handle multiple client messages
	for (;;)
	{
		len = sizeof(struct sockaddr_un);

		//receive msg and capture client's address
		numBytes = recvfrom(sfd, buf, BUF_SIZE, 0, (struct sockaddr *) &claddr, &len);
		if (numBytes == -1)
		{
			if (errno == EINTR)
				continue;
			errExit("recvfrom");
		}

		printf("Server received %ld bytes from %s\n", 
			(long) numBytes, claddr.sun_path);

		//convert each character to uppercase
		for (j = 0; j < numBytes; j++)
			buf[j] = toupper((unsigned char) buf[j]);

		//send uppercase msg back to client
		if (sendto(sfd, buf, numBytes, 0, (struct sockaddr *) &claddr, len) != 
				numBytes)
			fatal("sendto");

		printf("Sent %ld bytes back to %s\n", (long) numBytes, claddr.sun_path);
	}

	return 0;	//unreachable
}


			









