#ifndef EX3_SEQNUM_SOCKET_H
#define EX3_SEQNUM_SOCKET_H

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include "tlpi_hdr.h"

//well known socket path for the server
#define SERVER_SOCKET_PATH "/tmp/seqnum_sv.sock"

//max number of pending connections in server's listen queue
#define BACKLOG 5

//request structure: sent from client to server
struct request
{
	pid_t pid;
	int seqLen;	//how may sequence numbers the client wants
};

//response structure: sent from server to client
struct response
{
	int seqNum;	//the starting sequence number allocated
};

#endif

/*NOTES:
 * Key difference from FIFO version:
FIFOs: Required creating a unique FIFO for each client (/tmp/seqnum_cl.PID)

Sockets: Use a single server socket - each client gets its own connection 
descriptor automatically when accept() is called */
