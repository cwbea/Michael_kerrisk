#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(void)
{
	int sockfd;
	struct sockaddr_in addr;
	socklen_t addr_len;

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	printf("TCP socket created successfully.\n");

	printf("Skipping bind() - calling listen directly...\n");

	if (listen(sockfd, 5) == -1)
	{
		perror("listen");
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	printf("listen() called successfully.\n");

	addr_len = sizeof(addr);

	memset(&addr, 0, sizeof(addr));

	if (getsockname(sockfd, (struct sockaddr *)&addr, &addr_len) == -1)
	{
		perror("getsockname");
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	printf("\n");

	printf("Socket address information (assigned by kernel):\n");
	printf("-------------------------------------------------\n");
	printf("IP Address:	%s\n", inet_ntoa(addr.sin_addr));
	printf("Ephemeral Port:	%d\n", ntohs(addr.sin_port));
	printf("-------------------------------------------------\n");
	printf("\nThis demonstrates that when bind is omitted, the kernel implicitly\n");
	printf("binds the socket to INADDR_ANY and an ephemeral port when listen is \n");
	printf("called.\n");

	close(sockfd);
	printf("\nSocket closed. Program completed successfully.\n");

	exit(EXIT_SUCCESS);
}

