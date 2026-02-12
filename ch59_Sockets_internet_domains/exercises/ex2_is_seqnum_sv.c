#define _DEFAULT_SOURCE
#include <netdb.h>
#include <signal.h>
#include "is_seqnum.h"
#include "ex2_inet_sockets.h"

#define BACKLOG 50

#define ADDRSTRLEN (NI_MAXHOST + NI_MAXSERV + 10)

int main(int argc, char *argv[])
{
	uint32_t seqNum;
    	char reqLenStr[INT_LEN];
    	char seqNumStr[INT_LEN];
    	struct sockaddr_storage claddr;
    	int lfd, cfd, reqLen;
    	socklen_t addrLen;
	char addrStr[ADDRSTRLEN];
	struct rlbuf rlbuf;

    	if (argc > 1 && strcmp(argv[1], "--help") == 0)
	   	 usageErr("%s [init-seq-num]\n", argv[0]);

    	seqNum = (argc > 1) ? getInt(argv[1], 0, "init-seq-num") : 0;

    	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
		    errExit("signal");

	//SIMPLIFIED: replaced lines of getaddrinfo/socket/bind/listen with one call
	lfd = inetListen(PORT_NUM, BACKLOG, NULL);
	if (lfd == -1)
		errExit("inetListen");

	for (;;)
	{
		addrLen = sizeof(struct sockaddr_storage);
		cfd = accept(lfd, (struct sockaddr *) &claddr, &addrLen);
		if (cfd == -1)
		{
			errMsg("accept");
			continue;
		}

		//SIMPLIFIED; replaced manual getnameinfo() with inetAddressStr()
		//convert client address to readable format ("host, port)"
		inetAddressStr((struct sockaddr *) &claddr, addrLen, addrStr, 
				ADDRSTRLEN);

		printf("Connection from %s\n", addrStr);

		//read client request: format is "number\n"
		readLineBufInit(cfd, &rlbuf);

		if (readLineBuf(&rlbuf, reqLenStr, INT_LEN) <= 0)
		{
			close(cfd);
			continue;
		}

		reqLen = atoi(reqLenStr);
		if (reqLen <= 0)
		{
			close(cfd);
			continue;
		}

		//send sequence number back to client
		snprintf(seqNumStr, INT_LEN, "%d\n", seqNum);
		if (write(cfd, seqNumStr, strlen(seqNumStr)) != (ssize_t)strlen(seqNumStr))
			fprintf(stderr, "Error on write");

		seqNum += reqLen;

		if (close(cfd) == -1)
			errMsg("close");
	}
}









