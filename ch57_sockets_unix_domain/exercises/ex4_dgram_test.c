#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_A "/tmp/somepath_a"
#define SOCKET_B "/tmp/somepath_b"
#define SOCKET_C "/tmp/somepath_c"

void error_exit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void cleanup_sockets(void)
{
	unlink(SOCKET_A);
	unlink(SOCKET_B);
	unlink(SOCKET_C);
}

int main(void)
{
	int sockA, sockB, sockC;
	struct sockaddr_un addrA, addrB;
	char buffer[100];	
	ssize_t numBytes;

	atexit(cleanup_sockets);

	unlink(SOCKET_A);
	unlink(SOCKET_B);
	unlink(SOCKET_C);

	sockA = socket(AF_UNIX, SOCK_DGRAM, 0);
	if (sockA == -1)
		error_exit("socket A");

	sockB = socket(AF_UNIX, SOCK_DGRAM, 0);
	if (sockB == -1)
		error_exit("socket B");

	sockC = socket(AF_UNIX, SOCK_DGRAM, 0);
	if (sockC == -1)
		error_exit("socket C");

	memset(&addrA, 0, sizeof(struct sockaddr_un));
	addrA.sun_family = AF_UNIX;
	strncpy(addrA.sun_path, SOCKET_A, sizeof(addrA.sun_path) - 1);

	if (bind(sockA, (struct sockaddr *) &addrA, sizeof(struct sockaddr_un)) == -1)
		error_exit("bind A");


	memset(&addrB, 0, sizeof(struct sockaddr_un));
	addrB.sun_family = AF_UNIX;
	strncpy(addrB.sun_path, SOCKET_B, sizeof(addrB.sun_path) - 1);

	if (bind(sockB, (struct sockaddr *) &addrB, sizeof(struct sockaddr_un)) == -1)
		error_exit("bind B");

	printf("Created and bound socket A to %s\n", SOCKET_A);
	printf("Created and bound socket B to %s\n", SOCKET_B);
	printf("Created socket C (unbound)\n");

	//connect() socket A to socket B
	//A can now use send() instead of sento() to reach B
	if (connect(sockA, (struct sockaddr *) &addrB, sizeof(struct sockaddr_un)) == -1)
		error_exit("connect A to B");

	printf("Connected socket A to socket B\n");
	printf("\n- - - THE EXPERIMENT - - -\n");

	strcpy(buffer, "Hello from socket C!");

	printf("Attempting to send from C to A...\n");
	numBytes = sendto(sockC, buffer, strlen(buffer), 0, (struct sockaddr *) &addrA,
			sizeof(struct sockaddr_un));

	if (numBytes == -1)
	{
		printf("sendto() FAILED: %s\n", strerror(errno));
		printf("Reason: Socket A is connected to B and may reject other senders\n");
	}
	else
	{
		printf("sendto() SUCCEEDED: sent %zd bytes from C to A\n", numBytes);
		
		printf("Attempting to receive on socket A...\n");
		
		numBytes = recv(sockA, buffer, sizeof(buffer) - 1, 0);
		if (numBytes == -1)
		{
			printf("recv FAILED: %s\n", strerror(errno));
		}
		else if (numBytes == 0)
		{
			printf("recv() returned 0 bytes (no data)\n");
		}
		else
		{
			buffer[numBytes] = '\0';
			printf("recv() SUCCEEDED: Received %zd bytes: '%s'\n", numBytes,
					buffer);
		}
	}

	printf("\n--- INTERPRETATION ---\n");

	printf("On this system:\n");
	if (numBytes == -1)
	{
		printf("connect() on datagram sockets creates an EXCLUSIVE relationship\n");
		printf("Socket A rejects datagrams from sender other than B\n");
		printf("This is RESTRICTIVE behavior (uncommon)\n");
	}
	else
	{
		printf("connect() on datagram sockets only sets a DEFAULT destination\n");
		printf("Socket A still accepts datagrams from ANY sender (including C)\n");
		printf("This is permissive behaior (most common on linux/BSD)\n");
	}

	printf("\n--- ADDITIONAL TEST: Can A still send to B? ---\n");

	strcpy(buffer, "Message from A to B");
	numBytes = send(sockA, buffer, strlen(buffer), 0);
	if (numBytes == -1)
	{
		printf("send() from A to B failed: %s\n", strerror(errno));
	}
	else
	{
		printf("send() from A to B SUCCEEDED: sent %zd bytes\n", numBytes);

		//try to receive on socket B
		numBytes = recv(sockB, buffer, sizeof(buffer) - 1, 0);
		if (numBytes > 0)
		{
			buffer[numBytes] = '\0';
			printf("recv() on B SUCCEEDED: Received '%s'\n", buffer);
		}
	}

	close(sockA);
	close(sockB);
	close(sockC);

	printf("\nTest complete - sockets closed and cleaned up\n");

	return EXIT_SUCCESS;
}





	




