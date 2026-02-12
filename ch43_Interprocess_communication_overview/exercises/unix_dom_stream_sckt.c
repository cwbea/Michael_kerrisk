#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>
#include <sys/wait.h>

#define SOCKET_PATH "/tmp/ud_stream_bw"

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <numBlocks> <blockSize>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int numBlocks = atoi(argv[1]);
	int blockSize = atoi(argv[2]);

	if (numBlocks <= 0 || blockSize <= 0)
	{
		fprintf(stderr, "Both numBlocks and blockSize must be positive"
				" integers\n");
		exit(EXIT_FAILURE);
	}

	int listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (listen_fd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}
	

	//prepare socket address
	struct sockaddr_un addr;
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) -1);	

	//remove any old socket file
	unlink(SOCKET_PATH);

	//bind the socket
	if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1)
	{
		perror("bind");
		exit(EXIT_FAILURE);
	}

	//make the socket ready to accept connections
	if (listen(listen_fd, 1) == -1)
	{
		perror("listen");
		exit(EXIT_FAILURE);
	}


	pid_t pid = fork();
	if (pid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		//child: sender
		int client_fd = socket(AF_UNIX, SOCK_STREAM, 0);
		if (client_fd == -1)
		{
			perror("socket");
			exit(EXIT_FAILURE);
		}

		if (connect(client_fd, (struct sockaddr *)&addr, 
					sizeof(struct sockaddr_un)) == -1)
		{
			perror("connect");
			exit(EXIT_FAILURE);
		}

		//create a data block to send repeatedly
		char *buffer = malloc(blockSize);
		memset(buffer, 'A', blockSize);

		for (int i = 0; i < numBlocks; i++)
		{
			if (write(client_fd, buffer, blockSize) != blockSize)
			{
				perror("write");
				exit(EXIT_FAILURE);
			}
		}

		free(buffer);
		close(client_fd);
		exit(EXIT_SUCCESS);
	}
	else
	{
		//parent accepts the connection
		int conn_fd = accept(listen_fd, NULL, NULL);
		if (conn_fd == -1)
		{
			perror("accept");
			exit(EXIT_FAILURE);
		}

		char *buffer = malloc(blockSize);

		struct timeval start, end;
		gettimeofday(&start, NULL);

		for (int i = 0; i < numBlocks; i++)
		{
			ssize_t bytesRead = read(conn_fd, buffer, blockSize);
			if (bytesRead != blockSize)
			{
				perror("read");
				exit(EXIT_FAILURE);
			}
		}

		gettimeofday(&end, NULL);

		double elapsed = (end.tv_sec - start.tv_sec) +
			         (end.tv_usec - start.tv_usec) /1e6;

		double totalBytes = (double)numBlocks * blockSize;
		double bandwidth = totalBytes / elapsed;

		printf("Transferred %.0f bytes in %.6f seconds\n", totalBytes, elapsed);
		printf("Bandwidth: %.2f bytes/second (%.2f MB/s)\n", bandwidth,
				bandwidth / (1024 * 1024));


		free(buffer);
		close(conn_fd);
		close(listen_fd);
		unlink(SOCKET_PATH);
		wait(NULL);
	}

	exit(EXIT_SUCCESS);
}




