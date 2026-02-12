#include "id_echo.h"
#include <unistd.h>

int main(int argc, char *argv[])
{
	int sfd, j;
	size_t len;
	ssize_t numRead;
	char buf[BUF_SIZE];
	struct addrinfo hints, *result, *rp;
	int s;

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s: host msg...\n", argv[0]);

	memset(&hints, 0, sizeof(struct addrinfo));

	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_DGRAM;

	//resolve hostname (argv[1]) and service (SERVICE)
	//result is a linked list of addrinfo structures
	s = getaddrinfo(argv[1], SERVICE, &hints, &result);
	if (s != 0)
		fatal("getaddrinfo: %s", gai_strerror(s));

	//prefer ipv4 for better compatibility
	//pointer to store first ipv4 address found
	struct addrinfo *ipv4_addr = NULL;

	//iterate through returned address list
	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		//check if this entry is ipv4
		if (rp->ai_family == AF_INET)
		{
			//save ipv4 address and stop searching
			ipv4_addr = rp;
			break;
		}
	}

	//if ipv4 was found, use it: otherwise fall back to first result
	rp = ipv4_addr ? ipv4_addr : result;

	//create a UDP socket using selected address parameters
	sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
	if (sfd == -1)
		fatal("Could not create socket");

	//loop over msg arg provided on cmd line
	for (j = 2; j < argc; j++)
	{
		//get length of current msg
		len = strlen(argv[j]);

		//since UDP is connectionless, destination address is provided each time
		if (sendto(sfd, argv[j], len, 0, rp->ai_addr, rp->ai_addrlen) !=
				(ssize_t)len)
			fatal("partial/failed write");

		//NULLs indicate we don't care who sent it back
		numRead = recvfrom(sfd, buf, BUF_SIZE, 0, NULL, NULL);
		if (numRead == -1)
			errExit("recvfrom");

		printf("[%ld bytes] %.*s\n", (long)numRead, (int)numRead, buf);
	}

	freeaddrinfo(result);

	close(sfd);

	exit(EXIT_SUCCESS);
}



