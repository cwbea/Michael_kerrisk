#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SERVER_PORT 50000
#define BUFFER_SIZE 4096

int main(int argc, char *argv[])
{
	int sockfd;
	struct sockaddr_in server_addr;
	//pointer to hostent structure for DNS resolution
	struct hostent *server_host;
	char buffer[BUFFER_SIZE];
	ssize_t bytes_read;
	size_t cmd_len;
	ssize_t bytes_written;

	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s server-host 'shell-command'\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	printf("Connecting to %s...\n", argv[1]);

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	server_host = gethostbyname(argv[1]);
	if (server_host == NULL)
	{
		fprintf(stderr, "Error: Could not resolve hostname '%s'\n", argv[1]);
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(SERVER_PORT);

	//copy the resolved IP address into the server address structure
	memcpy(&server_addr.sin_addr, server_host->h_addr_list[0], server_host->h_length);

	if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
	{
		perror("connect");
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	printf("Connected. Sending command: %s\n", argv[2]);

	cmd_len = strlen(argv[2]);
	
	bytes_written = write(sockfd, argv[2], cmd_len);
	if (bytes_written == -1 || (size_t)bytes_written != cmd_len)
	{
		perror("write");
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	//shutdown the write half of the socet to signal EOF to server
	if (shutdown(sockfd, SHUT_WR) == -1)
	{
		perror("shutdown");
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	printf("\n------Command Output-------\n");

	while ((bytes_read = read(sockfd, buffer, BUFFER_SIZE - 1)) > 0)
	{
		buffer[bytes_read] = '\0';
		printf("%s", buffer);
	}

	if (bytes_read == -1)
	{
		perror("read");
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	printf("------End of Output ------\n");
	close(sockfd);
	printf("Connection closed.\n");

	exit(EXIT_SUCCESS);
}



	



