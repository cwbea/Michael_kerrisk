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
	struct rlbuf rlb;	

	if (argc < 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s server-host [sequence-len]\n", argv[0]);

	//prepare hints for getaddrinfo() to get server address info
	hints.ai_canonname = NULL;
	hints.ai_addr = NULL;
	hints.ai_next = NULL;
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_NUMERICSERV;

	//get list of addresses for the server
	if (getaddrinfo(argv[1], PORT_NUM, &hints, &result) != 0)
		errExit("getaddrinfo");

	//try each address until we successfully connect
	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		//create socket using address paramters from the current
		//address structure (rp)
		cfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (cfd == -1)
			continue;	//on error, try next address

		//attempt to connect this socket to the server address
		//and port contained in rp
		if (connect(cfd, rp->ai_addr, rp->ai_addrlen) != -1)
			break;		//success - connected

		close(cfd);		//connect failed: close and try next address
	}

	if (rp == NULL)
		fatal("Could not connect socket to any address");

	freeaddrinfo(result);	//free the address list

	//initialize read line buffer with the connected socket
	readLineBufInit(cfd, &rlb);

	//send requested sequence length to server with terminating newline
	reqLenStr = (argc > 2) ? argv[2] : "1";
	char reqWithNewLine[INT_LEN + 2];
	snprintf(reqWithNewLine, sizeof(reqWithNewLine), "%s\n", reqLenStr);

	if (write(cfd, reqWithNewLine, strlen(reqWithNewLine)) != 
			(ssize_t)strlen(reqWithNewLine))
		fatal("Partial/failed write (reqLenStr)");

	//read sequence number from server using buffered reading
	numRead = readLineBuf(&rlb, seqNumStr, INT_LEN);
	if (numRead == -1)
		errExit("readLineBuf");

	if (numRead == 0)
		fatal("Unexpected EOF from server");

	//display the sequence number received from server
	printf("Sequence number: %s", seqNumStr);

	exit(EXIT_SUCCESS);
}
	


	








