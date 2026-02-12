#include "i6d_ucase.h"

int main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;

	struct sockaddr_in6 svaddr;		//server's ipv6 address structure
	struct sockaddr_in6 claddr;
	int sfd;
	ssize_t numBytes;
	socklen_t len;				//length of client address structure
	char buf[BUF_SIZE];			//buffer to store received msg
	char claddrStr[INET6_ADDRSTRLEN]; 	//string to hold client IP address
	int j;					//loop counter for character conversion

	//create ipv6 udp socket
	sfd = socket(AF_INET6, SOCK_DGRAM, 0);
	if (sfd == -1)
		errExit("socket");

	//initialise server address structure
	memset(&svaddr, 0, sizeof(struct sockaddr_in6));
	svaddr.sin6_family = AF_INET6;		//ipv6 protocol
	svaddr.sin6_addr = in6addr_any; 	//(::)accept connection  on any interface
	svaddr.sin6_port = htons(PORT_NUM);	//convert port to network byte order

	//bind socket to address and port
	if (bind(sfd, (struct sockaddr *) &svaddr, sizeof(struct sockaddr_in6)) == -1)
		errExit("bind");

	printf("Server is listening on port %d...\n", PORT_NUM);

	//infinite loop to handle multiple client requests
	for (;;)
	{
		len = sizeof(struct sockaddr_in6);

		//receive datagram from any client
		numBytes = recvfrom(sfd, buf, BUF_SIZE, 0, (struct sockaddr *) &claddr, &len);
		if (numBytes == -1)
			errExit("recvfrom");

		//convert client's ipv6 address to readable string
		if (inet_ntop(AF_INET6, &claddr.sin6_addr, claddrStr, INET6_ADDRSTRLEN)
				== NULL)
			printf("Couldn't convert client address to string\n");
		else
			printf("Server received %ld bytes from (%s, %u)\n",
				(long) numBytes, claddrStr, ntohs(claddr.sin6_port));

		//convert each character to uppercase
		for (j = 0; j < numBytes; j++)
			buf[j] = toupper((unsigned char) buf[j]);

		//send the uppercase msg back to client
		if (sendto(sfd, buf, numBytes, 0, (struct sockaddr *) &claddr, len) !=
				numBytes)
			fatal("sendto");
	}
}

		







