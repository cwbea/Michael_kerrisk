#define _DEFAULT_SOURCE
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>
#include <unistd.h>
#include <netdb.h>
#include "ex2_inet_sockets.h"
#include "tlpi_hdr.h"

//attempts to connect to a remote host and service using the given socket TCP/IP
int inetConnect(const char *host, const char *service, int type)
{
	struct addrinfo hints;
	struct addrinfo *result = NULL;
	struct addrinfo *rp;
	int sfd = -1;
	int ret;

	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = type;

	ret = getaddrinfo(host, service, &hints, &result);
	if (ret != 0)
	{
		errno = ENOSYS; //function not implemented - legacy systems
		return -1;
	}

	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (sfd == -1)
			continue;

		if (connect(sfd, rp->ai_addr, rp->ai_addrlen) == 0)
			break;

		close(sfd);
		sfd = -1;
	}

	freeaddrinfo(result);

	return (rp == NULL) ? -1 : sfd;
}

//private function: create and optionally listen on a socket bound to 'service'. 
//used by inetBind and inetListen
static int inetPassiveSocket(const char *service, int type, socklen_t *addrlen,
			     bool doListen, int backlog)
{
	struct addrinfo hints;
	struct addrinfo *result = NULL;
	struct addrinfo *rp;
	int sfd;
	int optval = 1;
	int ret;

	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = type;
	hints.ai_flags = AI_PASSIVE;

	ret = getaddrinfo(NULL, service, &hints, &result);
	if (ret != 0)
		return -1;

	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (sfd == -1)
			continue;

		if (doListen)
		{
			if (setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &optval, 
					sizeof(optval)) == -1)
			{
				close(sfd);
				sfd = -1;
				continue;
			}
		}

		if (bind(sfd, rp->ai_addr, rp->ai_addrlen) == 0)
			break;

		close(sfd);
		sfd = -1;
	}

	if (rp != NULL && doListen)
	{
		if (listen(sfd, backlog) == -1)
		{
			close(sfd);
			freeaddrinfo(result);
			return -1;
		}
	}

	if (rp != NULL && addrlen != NULL)
		*addrlen = rp->ai_addrlen;

	freeaddrinfo(result);
	return (rp == NULL) ? -1 : sfd;
}

//sets up a listening TCP socket bound to 'service' (port as string)
//with provided backlog: returns sfd on success, -1 on failure
//suitable for datagram servers and custom TCP handling
int inetListen(const char *service, int backlog, socklen_t *addrlen)
{
	//calls the common helper for servers with SOCK_STREAM (TCP)
	//doListen = TRUE
	return inetPassiveSocket(service, SOCK_STREAM, addrlen, true, backlog);
}

//sets up a bound server socket (TCP or UDP), doesn't listen
//returns sfd bound to a local address on success, -1 on failure
int inetBind(const char *service, int type, socklen_t *addrlen)
{
	//calls the common helper with doListen=false and backlog=0
	return inetPassiveSocket(service, type, addrlen, false, 0);
}

// Converts a sockaddr address and length into a string like "(host, service)".
// Returns: addrStr (user-provided buffer, always NUL-terminated).
char *inetAddressStr(const struct sockaddr *addr, socklen_t addrlen, char *addrStr,
		     int addrStrlen)
{
	char host[NI_MAXHOST], service[NI_MAXSERV];
	//translate sockaddr address into printable host/service number
	if (getnameinfo(addr, addrlen, host, NI_MAXHOST, service, NI_MAXSERV,
			NI_NUMERICSERV) == 0)
		snprintf(addrStr, addrStrlen, "(%s, %s)", host, service);
	else
		snprintf(addrStr, addrStrlen, "(?UNKNOWN?)");
	addrStr[addrStrlen - 1] = '\0';
	return addrStr;
}
