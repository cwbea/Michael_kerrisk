#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define SOCKET_PATH "/tmp/unix_dgram_socket"

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <numBlocks> <blockSize>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int numBlocks = atoi(argv[1]);
	int blockSize = atoi(argv[2]);

	int sockfd;
	struct sockaddr_un addr;

	//create a unix domain datagram socket 
	sockfd = socket(AF_UNIX, SOCK_DGRAM, 0);
	if (sockfd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	//remove any existing socket
	unlink(SOCKET_PATH);

	//set up the socket address structure
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

	//Bind the socket to the file path
	if (bind(sockfd, (struct sockaddr *) &addr, sizeof(struct sockaddr_un)) == -1)
	{
		perror("bind");
		exit(EXIT_FAILURE);
	}

	pid_t pid = fork();

	if (pid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}
	else if (pid == 0)
	{
		struct sockaddr_un parent_addr;
		int send_sock;

		//create a new socket for sending
		send_sock = socket(AF_UNIX, SOCK_DGRAM, 0);
		if (send_sock == -1)
		{
			perror("socket (child)");
			exit(EXIT_FAILURE);
		}

		memset(&parent_addr, 0, sizeof(struct sockaddr_un));
		parent_addr.sun_family = AF_UNIX;
		strncpy(parent_addr.sun_path, SOCKET_PATH, 
				sizeof(parent_addr.sun_path) - 1);

		//allocate and fill a data block
		char *data = malloc(blockSize);
		memset(data, 'A', blockSize);

		//send num_blocks message
		for (int i = 0; i < numBlocks; i++)
		{
			if (sendto(send_sock, data, blockSize, 0,
				(struct sockaddr *)&parent_addr,
				sizeof(struct sockaddr_un)) == -1)
			{
				perror("sendto");
				exit(EXIT_FAILURE);
			}
		}

		free(data);
		close(send_sock);
		printf("Child: Finished sending %d blocks.\n", numBlocks);
		exit(EXIT_SUCCESS);
	}
	else
	{
		//Parent
		char *buffer = malloc(blockSize);
		struct timespec start, end;
		ssize_t received;

		//record start time
		clock_gettime(CLOCK_MONOTONIC, &start);

		for (int i = 0; i < numBlocks; i++)
		{
			received = recv(sockfd, buffer, blockSize, 0);
			if (received == -1)
			{
				perror("recv");
				exit(EXIT_FAILURE);
			}
		}

		//record end time
		clock_gettime(CLOCK_MONOTONIC, &end);

		free(buffer);
		close(sockfd);

		double elapsed = (end.tv_sec - start.tv_sec) +
				 (end.tv_nsec - start.tv_nsec) / 1e9;

		double total_bytes = (double) numBlocks * blockSize;
		double bandwidth_MBps = (total_bytes / (1024.0 * 1024.0)) / elapsed;

					 

		printf("Parent: Received %d blocks of %d bytes in %.6f seconds.\n", 
				numBlocks, blockSize, elapsed);

		printf("Bandwidth: %.2f MB/s\n", bandwidth_MBps);

	}

	exit(EXIT_SUCCESS);
}
					
	

