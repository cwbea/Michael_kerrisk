#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <errno.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

//structure to hold info about each connected client
typedef struct
{
	int normal_fd;
	int priority_fd;
	int active;
} ClientInfo;

void error_exit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int main()
{
	int listen_fd;
	struct sockaddr_in server_addr;
	struct sockaddr_in client_addr = {0};
	socklen_t client_len;
	ClientInfo clients[MAX_CLIENTS];
	fd_set read_fds;	//set of file descriptors to monitor for reading
	int max_fd;		//highest fd number needed by select
	char buffer[BUFFER_SIZE];
	int i;

	//initialize all client slots to inactive state
	for (i = 0; i < MAX_CLIENTS; i++)
	{
		clients[i].normal_fd = -1;
		clients[i].priority_fd = -1;
		clients[i].active = 0;
	}

	//create the main listening socket
	listen_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_fd < 0)
	{
		error_exit("socket() failed");
	}

	//set socket option to allow address reuse
	int opt = 1;
	if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		error_exit("setsockopt() failed");
	}

	//configure server address structure
	memset(&server_addr, 0, sizeof(server_addr));

	server_addr.sin_family = AF_INET;	//use IPV4 address family
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(SERVER_PORT);

	//bind the socket to the server address and port
	if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
	{
		error_exit("bind() failed");
	}

	//start listening for incoming connections
	if (listen(listen_fd, 5) < 0)
	{
		error_exit("listen() failed");
	}

	printf("Server listening on port %d...\n", SERVER_PORT);

	//main infinite server loop handles connections and data
	while (1)
	{
		FD_ZERO(&read_fds);
		FD_SET(listen_fd, &read_fds); 	//add listening socket to the set
		max_fd = listen_fd;

		//add all active client sockets to the read set 
		for (i = 0; i < MAX_CLIENTS; i++)
		{
			if (clients[i].active)
			{
				if (clients[i].normal_fd > 0)
				{
					FD_SET(clients[i].normal_fd, &read_fds);
					if (clients[i].normal_fd > max_fd)
					{
						max_fd = clients[i].normal_fd;
					}
				}

				if (clients[i].priority_fd > 0)
				{
					FD_SET(clients[i].priority_fd, &read_fds);
					if (clients[i].priority_fd > max_fd)
					{
						max_fd = clients[i].priority_fd;
					}
				}
			}
		}

		//wait for activity on any of the sockets
		int activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
		if (activity < 0)
		{
			if (errno == EINTR)
			{
				continue;
			}

			error_exit("select() failed");
		}

		//check if there's a new connection on the listening socket
		if (FD_ISSET(listen_fd, &read_fds))
		{
			client_len = sizeof(client_addr);
			int new_fd = 
				accept(listen_fd, (struct sockaddr *)&clients, &client_len);
			if (new_fd < 0)
			{
				perror("accept() failed");
				continue;
			}

			printf("New connection from %s:%d\n",
				inet_ntoa(client_addr.sin_addr),
				ntohs(client_addr.sin_port));

			//read the initial message from client
			//(contains port number and cookie)
			memset(buffer, 0, BUFFER_SIZE);
			ssize_t bytes_read = read(new_fd, buffer, BUFFER_SIZE - 1);
			if (bytes_read <= 0)
			{
				close(new_fd);
				continue;
			}

			//parse the client's listening port and security cookie
			//from the message
			int client_listen_port;
			char cookie[256];
			if (sscanf(buffer, "PORT:%d COOKIE:%255s", 
				&client_listen_port, cookie) != 2)
			{
				printf("Invalid initial message format\n");
				close(new_fd);
				continue;
			}

			printf("Client Listening port: %d, Cookie: %s\n",
				client_listen_port, cookie);

			//find a free client slot in our array
			int slot = -1;
			for (i = 0; i < MAX_CLIENTS; i++)
			{
				if (!clients[i].active)
				{
					slot = i;
					break;
				}
			}

			if (slot == -1)
			{
				printf("Max clients reached\n");
				close(new_fd);
				continue;
			}

			//create a socket to connect back to client for priority data
			int priority_fd = socket(AF_INET, SOCK_STREAM, 0);
			if (priority_fd < 0)
			{
				perror("priority socket() failed");
				close(new_fd);
				continue;
			}

			//setup address to connect to client's listening socket
			struct sockaddr_in priority_addr;
			memset(&priority_addr, 0, sizeof(priority_addr));
			priority_addr.sin_family = AF_INET;
			priority_addr.sin_addr = client_addr.sin_addr;
			priority_addr.sin_port = htons(client_listen_port);

			if (connect(priority_fd, (struct sockaddr *)&priority_addr,
						sizeof(priority_addr)) < 0)
			{
				perror("connect() to client priority socket failed");
				close(new_fd);
				close(priority_fd);
				continue;
			}

			//send the cookie back to client through priority socket 
			//for verification
			char cookie_msg[300];
			snprintf(cookie_msg, sizeof(cookie_msg), "COOKIE:%s", cookie);
			if (write(priority_fd, cookie_msg, strlen(cookie_msg)) < 0)
			{
				perror("write cookie failed");
				close(new_fd);
				close(priority_fd);
				continue;
			}

			//store the client's socket info in our array
			clients[slot].normal_fd = new_fd;
			clients[slot].priority_fd = priority_fd;
			clients[slot].active = 1;

			printf("Client %d fully connected "
				"(normal fd: %d, priority fd: %d)\n", 
				slot, new_fd, priority_fd);
		}


		//check all active clients for incoming data
		for (i = 0; i < MAX_CLIENTS; i++)
		{
			if (!clients[i].active)
			{
				continue;
			}

			//check normal socket for data
			if (clients[i].normal_fd > 0 &&
				FD_ISSET(clients[i].normal_fd, &read_fds))
			{
				memset(buffer, 0, BUFFER_SIZE);
				ssize_t bytes = read(clients[i].normal_fd, buffer, 
							BUFFER_SIZE - 1);
				if (bytes <= 0)
				{
					printf("Client %d normal connection closed\n", i);
					close(clients[i].normal_fd);
					close(clients[i].priority_fd);
					clients[i].active = 0;
					clients[i].normal_fd = -1;
					clients[i].priority_fd = -1;
				}
				else
				{
					printf("[Client %d NORMAL]: %s\n", i, buffer);
				}
			}

			//check priority socket for data
			if (clients[i].priority_fd > 0 &&
			    FD_ISSET(clients[i].priority_fd, &read_fds))
			{
				memset(buffer, 0, BUFFER_SIZE);
				ssize_t bytes = read(clients[i].priority_fd, buffer, 
						BUFFER_SIZE - 1);
				if (bytes <= 0)
				{
					printf("Client %d priority connection closed\n", i);
					close(clients[i].normal_fd);
					close(clients[i].priority_fd);
					clients[i].active = 0;
					clients[i].normal_fd = -1;
					clients[i].priority_fd = -1;
				}
				else
				{
					printf("[Client %d PRIORITY]: %s\n", i, buffer);
				}
			}
		}
	}

	close(listen_fd);

	exit(EXIT_SUCCESS);
}
						





