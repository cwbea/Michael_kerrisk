#include "ud_ucase.h"

int main(int argc, char *argv[])
{
	struct sockaddr_un svaddr, claddr;
	int sfd, j;
	size_t msgLen;
	ssize_t numBytes;
	char resp[BUF_SIZE];

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s msg...\n", argv[0]);

	//create the client socket
	sfd = socket(AF_UNIX, SOCK_DGRAM, 0);
	if (sfd == -1)
		errExit("socket");

	//initialize client address structure
	memset(&claddr, 0, sizeof(struct sockaddr_un));
	claddr.sun_family = AF_UNIX;

	//create UNIQUE pathname using process ID (PID)
	int n = snprintf(claddr.sun_path, sizeof(claddr.sun_path), "/tmp/ud_ucase_cl.%ld",
			(long) getpid());

	if ((size_t)n >= sizeof(claddr.sun_path))
		fatal("Client socket path too long");
	

	//bind client socket to this unique address
	//so server has a dynamic unique return address
	if (bind(sfd, (struct sockaddr *) &claddr, sizeof(struct sockaddr_un)) == -1)
		errExit("bind");

	printf("Client socket bound to %s\n", claddr.sun_path);

	//construct server's well known address
	memset(&svaddr, 0, sizeof(struct sockaddr_un));
	svaddr.sun_family = AF_UNIX;

	//copy the server's well-known pathname
	strncpy(svaddr.sun_path, SV_SOCK_PATH, sizeof(svaddr.sun_path) - 1);
	svaddr.sun_path[sizeof(svaddr.sun_path) - 1] = '\0';

	printf("Client ready to send to server at %s\n", SV_SOCK_PATH);

	//send msgs and receive responses
	//send each cmd-line arg to server
	for (j = 1; j < argc; j++)
	{
		msgLen = strlen(argv[j]); 	//get length of this msg

		//send msg to server
		if (sendto(sfd, argv[j], msgLen, 0, (struct sockaddr *)&svaddr,
			sizeof(struct sockaddr_un)) != (ssize_t) msgLen)
			fatal("sendto");

		printf("Sent message %d: '%s' (%zu bytes)\n", j, argv[j], msgLen);

		//receive response from server
		//NULL, NULL - we don't care who sent it, we know its the server
		numBytes = recvfrom(sfd, resp, BUF_SIZE, 0, NULL, NULL);
		if (numBytes == -1)
			errExit("recvfrom");

		//display the response (using printf precision for null-terminated data)
		printf("Response %d: %.*s\n", j, (int) numBytes, resp);
	}

	//cleanup
	if (close(sfd) == -1)
		errMsg("close");

	if (remove(claddr.sun_path) == - 1)
		errMsg("remove-%s", claddr.sun_path);

	printf("Client socket %s removed\n", claddr.sun_path);

	exit(EXIT_SUCCESS);
}















