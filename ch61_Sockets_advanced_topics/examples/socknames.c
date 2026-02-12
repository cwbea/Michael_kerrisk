#include "inet_sockets.h"
#include "tlpi_hdr.h"
#include <unistd.h>

int main(int argc, char *argv[])
{
	int listenFd, acceptFd, connFd;
	socklen_t len;
	void *addr;
	char addrStr[IS_ADDR_STR_LEN];

	if (argc != 2 || strcmp(argv[1], "--help") == 0)
		usageErr("%s service\n", argv[0]);

	listenFd = inetListen(argv[1], 5, &len);
	if (listenFd == -1)
		errExit("inetListen");

	connFd = inetConnect(NULL, argv[1], SOCK_STREAM);
	if (connFd == -1)
		errExit("inetConnect");

	acceptFd = accept(listenFd, NULL, NULL);
	if (acceptFd == -1)
		errExit("accept");

	//len was set to by inetListen to the appropriate size
	addr = malloc(len);
	if (addr == NULL)

		errExit("malloc");

	//get the local address of the client connection socket (connFd)
	if (getsockname(connFd, addr, &len) == -1)
		errExit("getsockname");

	printf("getsockname(connFd): %s\n",
			inetAddressStr(addr, len, addrStr, IS_ADDR_STR_LEN));

	//get the local address of the accepted connection socket (acceptFd)
	if (getsockname(acceptFd, addr, &len) == -1)
		errExit("getsockname");

	printf("getsockname(acceptFd): %s\n", 
			inetAddressStr(addr, len, addrStr, IS_ADDR_STR_LEN));

	//get the remote (peer) address of the client connection socket (connFd)
	if (getpeername(connFd, addr, &len) == -1)
		errExit("getpeername");

	printf("getpeername(connFd): %s\n",
			inetAddressStr(addr, len, addrStr, IS_ADDR_STR_LEN));

	//get the remote (peer) address of the accepted connection socket (acceptFd)
	if (getpeername(acceptFd, addr, &len) == -1)
		errExit("getpeername");

	printf("getpeername(acceptFd): %s\n",
			inetAddressStr(addr, len, addrStr, IS_ADDR_STR_LEN));

	//allow time to inspect connections e.g using netstat
	sleep(30);

	exit(EXIT_SUCCESS);
}
	




