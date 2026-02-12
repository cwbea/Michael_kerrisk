#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define SOCKNAME "/tmp/mysock"
#define BACKLOG 5 	//max pending connections
#define BUF_SIZE 256

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int main()
{
	int sfd;		//socket file descriptor
	struct sockaddr_un addr; //UNIX domain socket address structure
	int cfd;		//client file descriptor
	char buf[BUF_SIZE];	//buffer for reading and writing data
	ssize_t numRead; 	//number of bytes read

	//create the socket
	sfd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sfd == -1)
		errExit("socket");

	//remove any existing socket file to avoid Address already in use
	unlink(SOCKNAME);

	//initialize the address structure
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SOCKNAME, sizeof(addr.sun_path) - 1);

	printf("Step 1 Complete: Socket created and configured\n");

	//bind the socket to the address and start listening 
	if (bind(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1)
		errExit("bind");

	printf("Socket bound to %s\n", SOCKNAME);

	if (listen(sfd, BACKLOG) == -1)
		errExit("listen");

	printf("Step 2 Complete: Listening for connections (backlog: %d)\n", BACKLOG);

	//accept client connection and communicate
	printf("Step 3: Waiting for client communication...\n");

	cfd = accept(sfd, NULL, NULL);
	if (cfd == -1)
		errExit("accept");

	printf("Client connected!\n");

	//read data from client and echo it back
	while ((numRead = read(cfd, buf, BUF_SIZE)) > 0)
	{
		printf("Received %ld bytes: %.*s", numRead, (int)numRead, buf);

		//echo the data back to client
		if (write(cfd, buf, numRead) != numRead)
			errExit("write");
	}

	if (numRead == -1)
		errExit("read");

	printf("Step 3 Complete: Client disconnected\n");

	//cleanup
	close(cfd);
	close(sfd);
	unlink(SOCKNAME);	//remove socket file

	printf("\n PROGRAM COMPLETELY BUILT! Server terminated successfully.\n");

	exit(EXIT_SUCCESS);
}



