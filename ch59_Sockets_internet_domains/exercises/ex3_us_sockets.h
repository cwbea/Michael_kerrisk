#ifndef EX3_US_SOCKETS_H
#define EX3_US_SOCKETS_H

#include <sys/socket.h>
#include <sys/un.h>

#define UN_ADDR_STR_LEN 256

int unixConnect(const char *path, int type);
int unixListen(const char *path, int backlog);
int unixBind(const char *path, int type);
char *unixAddressStr(const struct sockaddr_un *addr, socklen_t addrlen,
		     char *addrStr, int addrStrlen);

#endif
