#define BSD_SOURCE

#include <netdb.h>
#include <stdint.h>
#include <inttypes.h>
#include "is_seqnum.h"

#define BACKLOG 50

int main(int argc, char *argv[])
{
	uint32_t seqNum;
	char reqLenStr[INT_LEN];	//buffer to store requested length from client
	char seqNumStr[INT_LEN];	//buffer to store sequence number to send back
	struct sockaddr_storage claddr; //storage for client address info
	int lfd, cfd;
	int optval, reqLen;		//optval = socket option, reqLen = requested length
	socklen_t addrlen;		//size of client address structure
	struct addrinfo hints;		//criteria for selecting socket addresses
	struct addrinfo *result, *rp;	//result = list head, rp = iterator
#define ADDRSTRLEN (NI_MAXHOST + NI_MAXSERV + 10)
	char addrStr[ADDRSTRLEN];	
	char host[NI_MAXHOST];		//buffer or client hostname
	char service[NI_MAXSERV];	//buffer for client service/port

	if (argc > 1 && strcmp(argv[1], "--help") == 0)
		usageErr("%s [init-seq-num]\n", argv[0]);

	//initialize sequence number from cmd line or default to 0
	seqNum = (argc > 1) ? getInt(argv[1], 0, "init-seq-num") : 0;

	//ignore SIGPIPE signal (broken pipe when client disconnects abruptly)
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
		errExit("signal");

	
	//zero out hints structure to avoid garbage values
	memset(&hints, 0, sizeof(struct addrinfo));
	
	//configure address resolution criteria
	hints.ai_canonname = NULL;
	hints.ai_addr = NULL;
	hints.ai_next = NULL;
	hints.ai_socktype = SOCK_STREAM;	      //TCP socket
	hints.ai_family = AF_UNSPEC;		     //allow IPV4 or IPV6
	hints.ai_flags = AI_PASSIVE | AI_NUMERICSERV; //creating server socket
						     //use wildcard IP + numeric port

	//get list of addresses we can bind to
	//NULL means bind to all available interfaces
	if (getaddrinfo(NULL, PORT_NUM, &hints, &result) != 0)
		errExit("getaddrinfo");

	//enable address reuse option
	optval = 1;

	//try each address in the list until we successfully bind
	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		//create socket with current address's parameters
		lfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (lfd == -1)
			continue;	//failed, try next address

		//allow reuse of local address (avoid "Address already in use" error)
		if (setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval))
				== -1)
			errExit("setsockopt");

		//try to bind socket to this address
		if (bind(lfd, rp->ai_addr, rp->ai_addrlen) == 0)
			break;	//success! stop searching

		//bind failed, close socket and try next address
		close(lfd);
	}

	if (rp == NULL)
		fatal("Could not bind socket to any address");

	//mark the bound socket as passive (ready to accept connections)
	if (listen(lfd, BACKLOG) == -1)
		errExit("listen");

	//free the address list (no longer needed)
	freeaddrinfo(result);

	//main server loop - handle clients iteratively
	for (;;)
	{
		//prepare to accept a connection
		addrlen = sizeof(struct sockaddr_storage);
		cfd = accept(lfd, (struct sockaddr *) &claddr, &addrlen);
		if (cfd == -1)
		{
			errMsg("accept");
			continue;
		}

		//convert client address to human-readable form
		if (getnameinfo((struct sockaddr *) &claddr, addrlen, host, NI_MAXHOST,
				service, NI_MAXSERV, 0) == 0)
			snprintf(addrStr, ADDRSTRLEN, "(%s, %s)", host, service);

		else
			snprintf(addrStr, ADDRSTRLEN, "(?UNKNOWN?)");

		printf("Connection from %s\n", addrStr);

		//read client's request (how many sequence numbers they want)
		if (readLine(cfd, reqLenStr, INT_LEN) <= 0)
		{
			close(cfd);
			continue;   //failed read, skip this client
		}

		//convert request string to integer
		reqLen = atoi(reqLenStr);
		if (reqLen <= 0)
		{
			close(cfd);
			continue;	//bad request, skip
		}

		//convert current sequence number to string
		snprintf(seqNumStr, INT_LEN, "%" PRIu32 "\n", seqNum);

		//send the starting sequence number to client
		if (write(cfd, seqNumStr, strlen(seqNumStr)) != (ssize_t)strlen(seqNumStr))
			fprintf(stderr, "Error on write");

		//update sequence number for next client 
		seqNum += reqLen;

		//close connection with this client
		if (close(cfd) == -1)
			errMsg("close");
	}
}



		


				







		
	

	





