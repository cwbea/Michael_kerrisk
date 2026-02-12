#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

#define SERVER_FIFO "server_fifo"
#define BUFFER_SIZE 100

int main()
{

	//open FIFO for writing in nonblocking mode
	int client_fd;
	client_fd = open(SERVER_FIFO, O_WRONLY | O_NONBLOCK);
	if (client_fd == -1)
	{
		if (errno == ENXIO)
		{
			printf("No server is reading yet; cannot open FIFO.\n");				exit(EXIT_FAILURE);
		}
		else
		{
			perror("open server fifo");
			exit(EXIT_FAILURE);
		}
	}
	
	//write a message to the server FIFO
	const char *msg = "Hello from nonblocking client!\n";
	ssize_t bytes_written;

	bytes_written = write(client_fd, msg, strlen(msg));
	if (bytes_written == -1)
	{
		if (errno == EAGAIN)
		{
			printf("FIFO not ready for writing (would block).\n");
		}
		else
		{
			perror("write");
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		printf("Wrote %zd bytes: %s", bytes_written, msg);
	}
	
	close(client_fd);

	exit(EXIT_SUCCESS);
}


