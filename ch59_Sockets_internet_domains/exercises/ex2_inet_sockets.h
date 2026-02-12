#ifndef EX2_INET_SOCKETS_H
#define EX2_INET_SOCKETS_H

#include <sys/socket.h>
#include <netdb.h>

//suggested length for string buffer that caller should pass to inetAddressStr().
//must be greater than (NI_MAXHOST + NI_MAXSERV + 4)
#define IS_ADDR_STR_LEN 4096 

int inetConnect(const char *host, const char *service, int type);

int inetListen(const char *service, int backlog, socklen_t *addrlen);

int inetBind(const char *service, int type, socklen_t *addrlen);

char *inetAddressStr(const struct sockaddr *addr, socklen_t addrlen, char *addStr,
	        	int addrStrlen);

#endif

