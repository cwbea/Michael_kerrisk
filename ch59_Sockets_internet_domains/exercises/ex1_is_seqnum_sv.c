#define _DEFAULT_SOURCE  //to get definitions of NI_MAXHOST and NI_MAXSERV from netdb.h
#include <netdb.h>
#include <signal.h>
#include "is_seqnum.h"

#define BACKLOG 50

#define ADDRSTRLEN (NI_MAXHOST + NI_MAXSERV + 10)

int main(int argc, char *argv[])
{
	uint32_t seqNum;		//sequence number counter
	char reqLenStr[INT_LEN];	//buffer for client's requested length as string
	char seqNumStr[INT_LEN];	
	struct sockaddr_storage claddr;	//storage for client's address (IPV4 or Ipv6)
	int lfd, cfd, optval, reqLen;
	socklen_t addrlen;		//length of client address structure
	struct addrinfo hints;
	struct addrinfo *result, *rp;
	char addrStr[ADDRSTRLEN];	//for combined client address string
	char host[NI_MAXHOST];		//for printable address
	char service[NI_MAXSERV];	//for printable oirt

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
		usageErr("%s [init-seq-num]\n", argv[0]);

	seqNum = (argc > 1) ? getInt(argv[1], 0, "init-seq-num") : 0;

	//ignore SIGPIPE (broken pipe) signals
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
		errExit("signal");

	//setup hints for getaddrinfo()
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_canonname = NULL;
	hints.ai_addr = NULL;
	hints.ai_next = NULL;
	hints.ai_socktype = SOCK_STREAM;  //TCP socket
	hints.ai_family = AF_UNSPEC; 	  //allow IPV4 or IPV6
	hints.ai_flags = AI_PASSIVE | AI_NUMERICSERV; //wildcard IP + numeric port in creating
						      //server socket

	//get list of addresses we can bind to 
	//NULL Means bind to all available interfaces
	if (getaddrinfo(NULL, PORT_NUM, &hints, &result) != 0)
		errExit("getaddrinfo");

	//enable address reuse option
	optval = 1;

	//walk through returned list until we find an address that works
	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		//create socket with address family, type and protocol from getaddrinfo
		lfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (lfd == -1)
			continue; //on error, try next address

		//allow reuse of local addresses (avoid "port reuse error")
		//allow bind to same address/port
		if (setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1)
			errExit("setsockopt");

		//bind socket to the address
		if (bind(lfd, rp->ai_addr, rp->ai_addrlen) == 0)
			break; //success - exit loop

		//bind() failed: close this socket and try next address
		close(lfd);
	}

	if (rp == NULL)
		fatal("Could not bind socket to any address");

	//make this a listening socket - ready to accept connection
	if (listen(lfd, BACKLOG) == -1)
		errExit("listen");

	//free the address list - no longer needed
	freeaddrinfo(result);

	//main server loop - handles client iteratively
	for (;;)
	{
		//set size of addr structure for accept()
		addrlen = sizeof(struct sockaddr_storage);

		//accept new client connection: fills claddr with client address info
		cfd = accept(lfd, (struct sockaddr *)&claddr, &addrlen);
		if (cfd == -1)
		{
			errMsg("accept");
			continue;  //try accepting the next connection
		}

		//resolve client name and port into human-readable strings
		if (getnameinfo((struct sockaddr *)&claddr, addrlen, host, 
				NI_MAXHOST, service, NI_MAXSERV, 0) == 0)
			snprintf(addrStr, ADDRSTRLEN, ("%s, %s"), host, service);
		else
			snprintf(addrStr, ADDRSTRLEN, "(?UNKNOWN?)");

		printf("Connection from %s\n", addrStr);

		//define buffered reader struct for this client's socket
		//so you'll read client data efficiently
		struct rlbuf rlbuf;
		readLineBufInit(cfd, &rlbuf); //initialize rlbuf with client's socket fd

		//read client request using buffered reading
		if (readLineBuf(&rlbuf, reqLenStr, INT_LEN) <= 0)
		{
			close(cfd);	//read failed
			continue;	//try next client
		}

		//convert client's request (string to integer)
		reqLen = atoi(reqLenStr);
		if (reqLen <= 0)	//bad/illegal request from client
		{
			close(cfd);
			continue;
		}

		//prepare response: send current sequence number as a line (string)
		snprintf(seqNumStr, INT_LEN, "%d\n", seqNum);

		//write response to client; handle write errors (client may disconnect early)
		if (write(cfd, seqNumStr, strlen(seqNumStr)) != (ssize_t)strlen(seqNumStr))
			fprintf(stderr, "Error on write\n");

		//advance global sequence number for next client
		seqNum += reqLen;

		//close client socket: (cleanup)
		if (close(cfd) == -1)
			errMsg("close");
	}

}




















