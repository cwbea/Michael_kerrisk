#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <syslog.h>
#include <signal.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "id_echo.h"
#include "become_daemon.h"

#define BACKLOG 50

int main(void)
{
	int tcpListenSock, udpSock;
	int connSock;
	fd_set readfds;
	int maxfd;
	int nready;
	ssize_t numRead, numWritten;
	socklen_t addrlen, len;
	struct sockaddr_storage claddr;
	char buf[BUF_SIZE];
	char addrStr[IS_ADDR_STR_LEN];

	if (becomeDaemon(0) == -1)
		errExit("becomeDaemon");

	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
		errExit("signal");

	tcpListenSock = inetListen(SERVICE, BACKLOG, &addrlen);
	if (tcpListenSock == -1)
	{
		syslog(LOG_ERR, "Could not create TCP listening socket (%s)", 
				strerror(errno));

		exit(EXIT_FAILURE);
	}

	udpSock = inetBind(SERVICE, SOCK_DGRAM, &addrlen);
	if (udpSock == -1)
	{
		syslog(LOG_ERR, "Could not create UDP socket (%s)", strerror(errno));
		exit(EXIT_FAILURE);
	}

	maxfd = (tcpListenSock > udpSock) ? tcpListenSock : udpSock;

	for (;;)
	{
		
		FD_ZERO(&readfds);
		//monitor the sockets
		FD_SET(tcpListenSock, &readfds);
		FD_SET(udpSock, &readfds);

		//wait for socket activity
		nready = select(maxfd + 1, &readfds, NULL, NULL, NULL);
		if (nready == -1)
		{
			if (errno == EINTR)
				continue;

			syslog(LOG_ERR, "select() error (%s)", strerror(errno));
			exit(EXIT_FAILURE);
		}

		//check for and handle pending TCP connection
		if (FD_ISSET(tcpListenSock, &readfds))
		{
			len = sizeof(struct sockaddr_storage);

			connSock = accept(tcpListenSock, (struct sockaddr *)&claddr, &len);
			if (connSock == -1)
			{
				syslog(LOG_ERR, "accept() error (%s)", strerror(errno));
				continue;
			}

			syslog(LOG_INFO, "TCP connection from %s", 
				inetAddressStr((struct sockaddr *)&claddr, len, addrStr,
					IS_ADDR_STR_LEN));

			while ((numRead = read(connSock, buf, BUF_SIZE)) > 0)
			{
				numWritten = write(connSock, buf, numRead);

				if (numWritten != numRead)
				{
					syslog(LOG_WARNING, 
					"Error echoing TCP response to %s (%s)",
					inetAddressStr((struct sockaddr *)&claddr, len,
					 addrStr, IS_ADDR_STR_LEN), strerror(errno));

					break;
				}
			}

			if (numRead == -1)
			{
				syslog(LOG_ERR, "read() error on TCP socket (%s)",
						strerror(errno));
			}

			if (close(connSock) == -1)
			{
				syslog(LOG_ERR, "close() error (%s)", strerror(errno));
			}
		}


		//check for and handle incoming UDP datagram
		if (FD_ISSET(udpSock, &readfds))
		{
			len = sizeof(struct sockaddr_storage);

			numRead = recvfrom(udpSock, buf, BUF_SIZE, 0, 
					(struct sockaddr *)&claddr, &len);

			if (numRead == -1)
			{
				syslog(LOG_ERR, "recvfrom() error (%s)", strerror(errno));
				continue;
			}

			syslog(LOG_INFO, "UDP datagram from %s", 
			     inetAddressStr((struct sockaddr *)&claddr, len,
				     addrStr, IS_ADDR_STR_LEN));

			if (sendto(udpSock, buf, numRead, 0, 
					(struct sockaddr *)&claddr, len) != numRead)
			{
				syslog(LOG_WARNING,
				  "Error echoing UDP response to %s (%s)",
				  inetAddressStr((struct sockaddr *)&claddr, len, addrStr,
					  IS_ADDR_STR_LEN), strerror(errno));
			}
		}
	}
}





							
				




