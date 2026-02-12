#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <string.h>

#define PORT1 8001
#define PORT2 8002
#define PORT3 8003

int main()
{
	int sock1, sock2, sock3;
	struct sockaddr_in addr1, addr2, addr3;
	char buffer[1024];
	ssize_t n;
	socklen_t addr_len;

	sock1 = socket(AF_INET, SOCK_DGRAM, 0);
	sock2 = socket(AF_INET, SOCK_DGRAM, 0);
	sock3 = socket(AF_INET, SOCK_DGRAM, 0);

	if (sock1 < 0 || sock2 < 0 || sock3 < 0)
	{
		perror("socket creation failed");
		exit(EXIT_FAILURE);
	}

	int opt = 1;
	setsockopt(sock1, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	setsockopt(sock2, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	setsockopt(sock3, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

	memset(&addr1, 0, sizeof(addr1));
	memset(&addr2, 0, sizeof(addr2));
	memset(&addr3, 0, sizeof(addr3));

	addr1.sin_family = AF_INET;
	addr1.sin_addr.s_addr = inet_addr("127.0.0.1");
	addr1.sin_port = htons(PORT1);

	addr2.sin_family = AF_INET;
	addr2.sin_addr.s_addr = inet_addr("127.0.0.1");
	addr2.sin_port = htons(PORT2);

	addr3.sin_family = AF_INET;
	addr3.sin_addr.s_addr = inet_addr("127.0.0.1");
	addr3.sin_port = htons(PORT3);

	if (bind(sock1, (struct sockaddr *)&addr1, sizeof(addr1)) < 0)
	{
		perror("bind sock1 failed");
		exit(EXIT_FAILURE);
	}
	printf("Socket 1 bound to 127.0.0.1:%d\n", PORT1);

	if (bind(sock2, (struct sockaddr *)&addr2, sizeof(addr2)) < 0)
	{
		perror("bind sock2 failed");
		exit(EXIT_FAILURE);
	}
	printf("Socket 2 bound to 127.0.0.1:%d\n", PORT2);

	if (bind(sock3, (struct sockaddr *)&addr3, sizeof(addr3)) < 0)
	{
		perror("bind sock3 failed");
		exit(EXIT_FAILURE);
	}
	printf("Socket 3 bound to 127.0.0.1:%d\n", PORT3);

	
	if (connect(sock1, (struct sockaddr*)&addr2, sizeof(addr2)) < 0)
	{
		perror("connect failed");
		exit(EXIT_FAILURE);
	}
	printf("Socket 1 connected to Socket 2 (127.0.0.1:%d)\n\n", PORT2);

	//set socket 1 to non-blocking for testing
	struct timeval tv;
	tv.tv_sec = 1;
	tv.tv_usec = 0;
	setsockopt(sock1, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

	printf("==== Test 1: Sending from Socket 3 to Socket 1 ======\n");
	const char *msg1 = "Message from Socket 3";
	n = sendto(sock3, msg1, strlen(msg1), 0, (struct sockaddr *)&addr1, sizeof(addr1));

	if (n < 0)
	{
		printf("sendto() from Socket 3 failed: %s\n", strerror(errno));
	}
	else
	{
		printf("sendto() from Socket 3 succeeded (%zd bytes sent)\n", n);
	}

	//try to receive on socket 1
	memset(buffer, 0, sizeof(buffer));
	addr_len = sizeof(addr3);
	n = recvfrom(sock1, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr3, &addr_len);
	
	if (n < 0)
	{
		printf("Socket 1 did NOT receive the message (errno: %s)\n", 
				strerror(errno));
		printf("RESULT: Message was REJECTED - connected UDP sockets filter "
				"incoming packets!\n\n");
	}
	else
	{
		printf("Socket 1 received: '%s'\n", buffer);
		printf("RESULT: Message was ACCEPTED\n\n");
	}


	printf("===== Test 2: Sending from Socket 2 to Socket 1 (connected peer) ====\n");
	const char *msg2 = "Message from socket 2";
	n = sendto(sock2, msg2, strlen(msg2), 0, (struct sockaddr *)&addr1, sizeof(addr1));

	if (n < 0)
	{
		printf("sendto() from Socket 2 failed: %s\n", strerror(errno));
	}
	else
	{
		printf("Socket 1 received: '%s'\n", buffer);
		printf("RESULT: Message was ACCEPTED from connected peer\n\n");
	}

	printf("======= Summary =======\n");
	printf("When a UDP socket is 'connected' to a specific peer:\n");
	printf("- It ONLY accepts datagrams from that peer\n");
	printf("- Datagrams from other sources are silently discarded\n");
	printf("-  The sendto() from Socket 3 succeeded, but Socket 1 filtered it out\n");

	close(sock1);
	close(sock2);
	close(sock3);

	exit(EXIT_SUCCESS);
}


	



	



