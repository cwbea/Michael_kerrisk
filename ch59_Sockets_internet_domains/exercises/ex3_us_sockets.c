#include <sys/socket.h>
#include <sys/un.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include "ex3_us_sockets.h"

//connect to a UNIX domain socket at a specified path
//returns sfd on success, -1 on failure
int unixConnect(const char *path, int type)
{
	//holds address info for UNIX domain sockets aka local domain or IPC sockets
	struct sockaddr_un addr;

	int sfd;

	if (path == NULL || strlen(path) >= sizeof(addr.sun_path))
		return -1; //path too long for UNIX socket

	//create socket of specified type (SOCK_STREAM or SOCK_DGRAM)
	sfd = socket(AF_UNIX, type, 0);
	if (sfd == -1)
		return -1;

	//build UNIX domain socket address structure
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, path, sizeof(addr.sun_path) - 1);

	//connect to the socket
	if (connect(sfd, (struct sockaddr *) &addr, sizeof(struct sockaddr_un)) == -1)
	{
		close(sfd);
		return -1;
	}

	return sfd; //return connected socket descriptor
}

//private helper function: creates and optonally listens on a UNIX socket
//used internally by both unixBind() and unixListen()
static int unixPassiveSocket(const char *path, int type, bool doListen, int backlog)
{
	struct sockaddr_un addr;
	int sfd;

	if (path == NULL || strlen(path) >= sizeof(addr.sun_path))
		return -1;

	sfd = socket(AF_UNIX, type, 0);
	if (sfd == -1)
		return -1;

	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, path, sizeof(addr.sun_path) -1);

	//prevent address already in use errors on server restart
	unlink(path);

	//bind socket to filesystem path
	if (bind(sfd, (struct sockaddr *) &addr, sizeof(struct sockaddr_un)) == -1)
	{
		close(sfd);
		return -1;
	}

	//if this is a stream socket for a server, set it to listen mode
	if (doListen)
	{
		if (listen(sfd, backlog) == -1)
		{
			close(sfd);
			unlink(path);
			return -1;
		}
	}

	return sfd;
}


//creates a listening UNIX domain stream socket at specified path
//returns sfd on success, -1 on failure
int unixListen(const char *path, int backlog)
{
	//call helper with doListen=true for TCP-style (SOCK_STREAM) server
	return unixPassiveSocket(path, SOCK_STREAM, true, backlog);
}

//create a bound UNIX domain socket (stream or datagram) at specified path
//returns: bound sfd on success, -1 on failure
int unixBind(const char *path, int type)
{
	//call helper with doListen=false for datagram servers or custome handling
	return unixPassiveSocket(path, type, false, 0);
}

//convert UNIX socket address structure to human- readable string
//returns addrStr (caller provided buff, always null-terminated)
char *unixAddressStr(const struct sockaddr_un *addr, socklen_t addrLen, char *addrStr,
		     int addrStrLen)
{
	if (addr == NULL || addrStr == NULL || addrStrLen <= 0)
	{
		if (addrStr != NULL && addrStrLen > 0)
		{
			addrStr[0] = '\0'; //return empty string on invalid input
		}

		return addrStr;
	}

	//check if this is an unamed/abstract socket
	if (addr->sun_path[0] == '\0')
	{
		if (addrLen > sizeof(sa_family_t) && addr->sun_path[1] != '\0')
		{
			snprintf(addrStr, addrStrLen, "@%.*s",
				 (int)(addrLen - sizeof(sa_family_t) - 1),
				  &addr->sun_path[1]);
		}
		else
		{
			snprintf(addrStr, addrStrLen, "(unamed)");
		}
	}
	else
	{
		snprintf(addrStr, addrStrLen, "%s", addr->sun_path);
	}

	addrStr[addrStrLen - 1] = '\0';

	return addrStr;
}

				       

