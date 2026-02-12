#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024
#define COOKIE_LENGTH 32

void error_exit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void generate_cookie(char *cookie, int length)
{
	static const char charset[] =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";

	int charset_size = sizeof(charset) - 1;

	for (int i = 0; i < length - 1; i++)
	{
		int index = rand() % charset_size;
		cookie[i] = charset[index];
	}

	cookie[length - 1] = '\0';
}

int main(int argc, char *argv[])
{
	int normal_fd;
	int priority_fd;
	int listen_fd;
	struct sockaddr_in server_addr;
	struct sockaddr_in listen_addr;
	struct sockaddr_in priority_addr;
	socklen_t addr_len;
	char buffer[BUFFER_SIZE];
	char cookie[COOKIE_LENGTH];
	const char *server_ip;

	if (argc < 2)
	{
		server_ip = "127.0.0.1";
	}
	else
	{
		server_ip = argv[1];
	}

	srand(time(NULL));

	generate_cookie(cookie, COOKIE_LENGTH);

	printf("Generated security cookie: %s\n", cookie);

	//step 1: create a listening socket on an ephemeral port
	listen_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_fd < 0)
	{
		error_exit("listen socket() failed");
	}

	//configure listening address structure to listen on any interface with an
        //ephemeral port (port 0)
	listen_addr.sin_family = AF_INET;
	listen_addr.sin_addr.s_addr = INADDR_ANY;
	listen_addr.sin_port = htons(0);  //let OS choose a free port

	//bind listening socket to get an ephemeral port
	if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) > 0)
	{
		error_exit("bind() for listen socket failed");
	}

	//get the actual port number assigned by the OS
	addr_len = sizeof(listen_addr);
	if (getsockname(listen_fd, (struct sockaddr *)&listen_addr, &addr_len) < 0)
	{
		error_exit("getsockname() failed");
	}

	//extract the ephemeral port number
	int ephemeral_port = ntohs(listen_addr.sin_port);
	printf("Client listening on ephemeral port: %d\n", ephemeral_port);

	//start listening on this socket
	if (listen(listen_fd, 1) < 0)
	{
		error_exit("listen() failed");
	}

	//step 2: create and connect the normal data socket to the server
	normal_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (normal_fd < 0)
	{
		error_exit("normal socket() failed");
	}

	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(SERVER_PORT);

	if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0)
	{
		error_exit("inet_pton() failed - invalid server address");
	}

	printf("Connecting to server at %s:%d...\n", server_ip, SERVER_PORT);
	if (connect(normal_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
	{
		error_exit("connect() to server failed");
	}

	printf("Normal connection established\n");

	//step 3: send ephemeral port number and cookie to server
	snprintf(buffer, BUFFER_SIZE, "PORT:%d COOKIE:%s", ephemeral_port, cookie);
	if (write(normal_fd, buffer, strlen(buffer)) < 0)
	{
		error_exit("write() initial message failed");
	}

	printf("Sent port and cookie to server\n");

	//step 4: wait for server to connect back on the priority socket
	printf("Waiting for server to connect on priority socket....\n");
	addr_len = sizeof(priority_addr);
	priority_fd = accept(listen_fd, (struct sockaddr *)&priority_addr, &addr_len);
	if (priority_fd < 0)
	{
		error_exit("accept() for priority connection failed");
	}

	printf("Server connected on priority socket\n");

	//step 5: verify the security cookie sent by the server
	memset(buffer, 0, BUFFER_SIZE);
	ssize_t bytes_read = read(priority_fd, buffer, BUFFER_SIZE - 1);
	if (bytes_read <= 0)
	{
		error_exit("read() cookie verification failed");
	}

	//parse the cookie from server's message
	char received_cookie[COOKIE_LENGTH];
	if (sscanf(buffer,  "COOKIE:%31s", received_cookie) != 1)
	{
		fprintf(stderr, "Invalid cookie format from server\n");
		close(normal_fd);
		close(priority_fd);
		close(listen_fd);
		exit(EXIT_FAILURE);
	}

	//compare received cookie with our original cookie
	if (strcmp(cookie, received_cookie) != 0)
	{
		fprintf(stderr, "Cookie verification FAILED! Possible security breach.\n");
		fprintf(stderr, "Expected: %s, Got: %s\n", cookie, received_cookie);
		close(normal_fd);
		close(priority_fd);
		close(listen_fd);
		exit(EXIT_FAILURE);
	}

	printf("Cookie verified successfully - connection is secure!\n");

	//not needed anymore
	close(listen_fd);  

	printf("\n=========Both connections established========\n");
	printf("Type messages in the format:\n");
	printf(" n: <message> - Send via NORMAL channel\n");
	printf(" p: <message> - Send via PRIORITY channel\n");
	printf(" q: 	      - Quit\n\n");

	//main loop: read user input and send via appropriate channel
	while (1)
	{
		printf("> ");
		fflush(stdout);

		if (fgets(buffer, BUFFER_SIZE, stdin) == NULL)
		{
			break;
		}

		size_t len = strlen(buffer);
		if (len > 0 && buffer[len - 1] == '\n')
		{
			buffer[len - 1] = '\0';
			len--;
		}

		if (len == 1 && buffer[0] == 'q')
		{
			printf("Closing connections...\n");
			break;
		}

		if (len < 3 || buffer[1] != ':')
		{
			printf("Invalid format. Use 'n: message', 'p:message', or 'q'\n");
			continue;
		}

		//determine which channel to use and send the message
		char channel = buffer[0];
		char *message = buffer + 2;

		if (channel == 'n')
		{
			if (write(normal_fd, message, strlen(message)) < 0)
			{
				perror("write to normal socket failed");
				break;
			}

			printf("Sent via NORMAL channel: %s\n", message);
		}
		else if (channel == 'p')
		{
			if (write(priority_fd, message, strlen(message)) < 0)
			{
				perror("write to priority socket failed");
				break;
			}
			printf("Sent via PRIORITY channel: %s\n", message);
		}
		else
		{
			printf("Unknown channel '%c'. Use 'n' or 'p'\n", channel);
		}
	}

	close(normal_fd);
	close(priority_fd);

	printf("Client terminated.\n");
	exit(EXIT_SUCCESS);
}





