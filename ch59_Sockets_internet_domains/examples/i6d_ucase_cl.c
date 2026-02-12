#include "i6d_ucase.h"

int main(int argc, char *argv[])
{
	int sfd;			//client sfd
	struct sockaddr_in6 svaddr;	//server's ipv6 addr struct 
	int j;
	size_t msgLen;			//length of current msg to send
	ssize_t numBytes;		//number of bytes received
	char resp[BUF_SIZE];		//buffer to store server's response
	char errBuf[256];		//for inet_pton error
	
	if (argc < 3 || strcmp(argv[1], "--help") == 0)
		usageErr("%s host-address msg...\n", argv[0]);

	//create ipv6 udp socket 
	sfd = socket(AF_INET6, SOCK_DGRAM, 0);
	if (sfd == -1)
		errExit("socket");

	//setup server address structure
	memset(&svaddr, 0, sizeof(struct sockaddr_in6));
	svaddr.sin6_family = AF_INET6;		//ipv6 protocol
	svaddr.sin6_port = htons(PORT_NUM);	//convert port 500002 to network byte order
	
	//client doesnt need to call bind like the server
	//The OS automatically assigns a random ephemeral port to the client
	
	//Client needs to convert user's text IP to binary for sendto() (network operations);
	//server converts binary (in server prog)  to text for display
	//convert text ip address to binary format
	if (inet_pton(AF_INET6, argv[1], &svaddr.sin6_addr) <= 0)
	{
		snprintf(errBuf, sizeof(errBuf), "inet_pton failed for address '%s'",
				argv[1]);

		fatal("errBuf");
	}

	for (j = 2; j < argc; j++)
	{
		//calculate length of current msg
		msgLen = strlen(argv[j]);

		//send msg to server
		if (sendto(sfd, argv[j], msgLen, 0, (struct sockaddr *) &svaddr,
				sizeof(struct sockaddr_in6)) != (ssize_t) msgLen)
			fatal("sendto");

		//receive uppercase response from server
		numBytes = recvfrom(sfd, resp, BUF_SIZE, 0, NULL, NULL);
		if (numBytes == -1)
			errExit("recvfrom");

		//display the response
		printf("Response %d: %.*s\n", j - 1, (int) numBytes, resp);
	}

	exit(EXIT_SUCCESS);
}





