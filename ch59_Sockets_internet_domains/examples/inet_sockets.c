#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

//client side function to create and connect an internet-domain
//socket to the specified host and service 
int inetConnect(const char *host, const char *service, int type)
{
	struct addrinfo hints;
	struct addrinfo *result, *rp;
	int sfd, s;

	//struct addrinfo tells getaddrinfo() what kind of socket we want
	//setup hints
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_UNSPEC;	//IPV4 or IPV6
	hints.ai_socktype = type;	//TCP or UDP
	
	//get list of possible addresses for this host/service
	s = getaddrinfo(host, service, &hints, &result);
	if (s != 0)
	{
		errno = ENOSYS;
		return -1;
	}

	//try each address until we succesfully connect
	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (sfd == -1)
			continue;	//socket creation failed; try next

		if (connect(sfd, rp->ai_addr, rp->ai_addrlen) != -1)
			break;		//success! connected

		close(sfd);		//connect failed, close and try next one
	}

	freeaddrinfo(result);		//free the linked list
	return (rp == NULL) ? -1 : sfd;
}

//private:  server foundation - creating a passive socket
static int inetPassiveSocket(const char *service, int type, socklen_t *addrlen, 
				Boolean doListen, int backLog)
{
	struct addrinfo hints;
	struct addrinfo *result, *rp;
	int sfd, optval, s;

	//setup hints for server side
	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_socktype = type;
	hints.ai_family = AF_UNSPEC;
	hints.ai_flags = AI_PASSIVE;	//use wildcard IP (0.0.0.0 or ::)

	//get list of addresses (NULL = wildcard address for binding)
	s = getaddrinfo(NULL, service, &hints, &result);
	if (s != 0)
		return -1;

	optval = 1;	//enable socket option

	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (sfd == -1)
			continue;	//try next address

		//SO_REUSEADDR allows quick restart of server on same port
		if (doListen)
		{
			if (setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &optval,
					sizeof(optval)) == -1)
			{
				close(sfd);
				freeaddrinfo(result);
				return -1;
			}
		}

		if (bind(sfd, rp->ai_addr, rp->ai_addrlen) == 0)
			break;	//successfully bound to address

		close(sfd);	//bind failed, try next
	}

	//if TCP sever, call listen() to mark socket as passive
	if (rp != NULL && doListen)
	{
		if (listen(sfd, backlog) == -1)
		{
			freeaddrinfo(result);
			return -1;
		}
	}

	//return the size of address structure if requested
	if (rp != NULL && addrlen != NULL)
		*addrlen = rp->ai_addrlen;	//store address length for caller


	freeaddrinfo(result);			//clean up linked list
	return (rp == NULL) ? -1 : sfd;
}

//public interface: create tcp server socket
int inetListen(const char *service, int backlog, socklen_t *addrlen)
{
	//doListen = TRUE, uses SOCK_STREAM (TCP)
	return inetPassiveSocket(service, SOCK_STREAM, addrlen, TRUE, backlog);
}

//public interface: create udp server socket (no listen needed)
int inetBind(const char *service, int type, socklen_t *addrlen)
{
	//doListen = FALSE (udp doesn't listen)
	return inetPassiveSocket(service, type, addrlen, FALSE, 0);
}
	

//converts binary socket address (struct sockaddr) into a readable string
char *inetAddessStr(const struct sockaddr *addr, socklen_t addrlen, char *addrStr, 
			int addrStrlen)
{
	char host[NI_MAXHOST];		//buffer for hostname/IP
	char service[NI_MAXSERV];	//buffer for port/service name

	//convert binary address to human-readable format
	//NI_NUMERICSERV flag: returns port number instead of service name
	if (getnameinfo(addr, addrlen, host, NI_MAXHOST, service, NI_MAXSERV,
			  NI_NUMERICSERV) == 0)
		//success: format as "(hostname, port)"
		snprintf(addrStr, addrStrlen, "(%s, %s)", host, service);

	else
		snprintf(addrStr, addStrlen, "(?UNKNOWN?)");

	addrStr[addrStrlen - 1] = '\0';
	return addrStr;
}
	
	
