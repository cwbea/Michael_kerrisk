#include <netdb.h>
#include "is_seqnum.h"
#include "ex2_inet_sockets.h"

int main(int argc, char *argv[])
{
	char *reqLenStr;
	char reqWithNewLine[INT_LEN + 2];
    	char seqNumStr[INT_LEN];
    	int cfd;
    	ssize_t numRead;
	struct rlbuf rlbuf;
       
	if (argc < 2 || strcmp(argv[1], "--help") == 0)
        usageErr("%s server-host [sequence-len]\n", argv[0]);

	//SIMPLIFIED: replaced lines of getaddrinfo/socket/connect with one call
	cfd = inetConnect(argv[1], PORT_NUM, SOCK_STREAM);
	if (cfd == -1)
		errExit("inetConnect");

	readLineBufInit(cfd, &rlbuf);

	reqLenStr = (argc > 2) ? argv[2] : "1";
	snprintf(reqWithNewLine, sizeof(reqWithNewLine), "%s\n", reqLenStr);

	if (write(cfd, reqWithNewLine, strlen(reqWithNewLine)) != 
			(ssize_t)strlen(reqWithNewLine))
		fatal("partial/failed write (reqLenStr)");

	numRead = readLineBuf(&rlbuf, seqNumStr, INT_LEN);
	if (numRead == -1)
		errExit("readLineBuf");

	if (numRead == 0)
		fatal("unexpected EOF from server");

	printf("Sequence number: %s", seqNumStr);

	exit(EXIT_SUCCESS);
}




