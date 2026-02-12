#include <netdb.h>
#include "is_seqnum.h"

int main(int argc, char *argv[])
{
	char *reqLenStr;
	char seqNumStr[INT_LEN];
	int cfd;
	ssize_t numRead;
	struct addrinfo hints;
	struct addrinfo *result, *rp;

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s server-host [sequence-len]\n", argv[0]);

	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_canonname = NULL;
	hints.ai_addr = NULL;
	hints.ai_next = NULL;
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_NUMERICSERV;

	//get list of addresses for the server
	if (getaddrinfo(argv[1], PORT_NUM, &hints, &result) != 0)
		errExit("getaddrinfo");

	//walk through returned list until we find an address that works
	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		//create a socket with this address info
		cfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (cfd == -1)
			continue; //socket creation failed, try next address

		//try to connect to the server using this socket
		if (connect(cfd, rp->ai_addr, rp->ai_addrlen) != -1)
			break;	//success! connection established

		//connect failed: close this socket and try next address
		close(cfd);
	}

	//check if we successfully connected
	if (rp == NULL)
		fatal("Could not connect socket to any address");

	//free the address list (we're done with it)
	freeaddrinfo(result);

	//determine sequence length to request (use argv[2] or default "1")
	reqLenStr = (argc > 2) ? argv[2] : "1";

	//send the requested length to server
	if (write(cfd, reqLenStr, strlen(reqLenStr)) != (ssize_t) strlen(reqLenStr))
		fatal("Partial/failed write (reqLenStr)");

	//send newline character to mark end of request
	if (write(cfd, "\n", 1) != 1)
		fatal("Partial/failed write (newline)");

	//read sequence number response from server
	numRead = readLine(cfd, seqNumStr, INT_LEN);
	if (numRead == -1)
		errExit("readLine");

	//check if server closed connection unexpectedly
	if (numRead == 0)
		fatal("Unexpected EOF from server");

	//display the sequence number we received
	printf("Sequence number: %s", seqNumStr);

	exit(EXIT_SUCCESS);	//closes 'cfd' automatically on exit
}

	










