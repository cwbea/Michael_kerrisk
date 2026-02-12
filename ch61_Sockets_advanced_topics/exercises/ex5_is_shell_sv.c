#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <errno.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>

#define SERVER_PORT 50000
#define MAX_CMD_SIZE 4096

void sigchld_handler(int sig)
{
	(void)sig;

	int saved_errno = errno;

	while (waitpid(-1, NULL, WNOHANG) > 0)
	{
		//
	}

	errno = saved_errno;
}

void handle_client(int client_fd)
{
	char cmd_buffer[MAX_CMD_SIZE];
	ssize_t total_bytes = 0;
	ssize_t bytes_read;

	while ((bytes_read = read(client_fd, cmd_buffer + total_bytes, 
					MAX_CMD_SIZE - total_bytes - 1)) > 0)
	{
		total_bytes += bytes_read;

		if (total_bytes >= MAX_CMD_SIZE - 1)
		{
			break;
		}
	}

	cmd_buffer[total_bytes] = '\0';

	printf("Executing command: %s\n", cmd_buffer);

	if (dup2(client_fd, STDOUT_FILENO) == -1)
	{
		perror("dup2 stdout");
		_exit(EXIT_FAILURE);
	}

	if (dup2(client_fd, STDERR_FILENO) == -1)
	{
		perror("dup2 stderr");
		_exit(EXIT_FAILURE);
	}

	close(client_fd);

	execl("/bin/sh", "sh", "-c", cmd_buffer, (char *)NULL);

	perror("execl");

	_exit(EXIT_FAILURE);
}

int main(void)
{
	int listen_fd;
	int client_fd;
	struct sockaddr_in server_addr;
	struct sockaddr_in client_addr;
	socklen_t client_len;
	pid_t pid;
	struct sigaction sa;
	int optval;

	printf("Remote Shell Server starting...\n");

	//IPV4 adddress
	listen_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_fd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1)
	{
		perror("setsockopt");
		exit(EXIT_FAILURE);
	}

	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	server_addr.sin_port = htons(SERVER_PORT);

	//bind the socket to the specified address and port
	if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
	{
		perror("bind");
		exit(EXIT_FAILURE);
	}

	if (listen(listen_fd, 10) == -1)
	{
		perror("listen");
		exit(EXIT_FAILURE);
	}

	printf("Server listening on port %d\n", SERVER_PORT);

	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = sigchld_handler;
	sa.sa_flags = SA_RESTART;

	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	for (;;)
	{
		client_len = sizeof(client_addr);

		client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
		if (client_fd == -1)
		{
			perror("accept");
			continue;
		}

		//info about connected client
		char client_ip[INET6_ADDRSTRLEN];
		inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
		printf("Connection from %s:%d\n", client_ip, ntohs(client_addr.sin_port));

		pid = fork();

		if (pid == -1)
		{
			perror("fork");
			close(client_fd);
			continue;
		}
		
		if (pid == 0)
		{
			close(listen_fd);
			handle_client(client_fd);
			//line not reached due to execl
			_exit(EXIT_FAILURE);
		}

		close(client_fd);
	}

	close(listen_fd);

	//never reached
	exit(EXIT_SUCCESS);
}



