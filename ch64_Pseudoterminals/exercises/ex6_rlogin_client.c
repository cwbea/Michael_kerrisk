#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define BUF_SIZE 1024

struct termios savedTermios;

int ttyModified = 0;

void restoreTerminal(void)
{
	if (ttyModified)
	{
		tcsetattr(STDIN_FILENO, TCSANOW, &savedTermios);
	}
}

void setRawMode(void)
{
	struct termios t;

	if (tcgetattr(STDIN_FILENO, &savedTermios) == -1)
	{
		perror("tcgetattr");
		exit(EXIT_FAILURE);
	}

	atexit(restoreTerminal);

	ttyModified = 1;

	t = savedTermios;

	t.c_lflag &= ~(ICANON | ECHO);
	t.c_iflag &= ~(ICRNL | IXON);
	t.c_oflag &= ~OPOST;
	t.c_cc[VMIN] = 1;
	t.c_cc[VTIME] = 0;

	if (tcsetattr(STDIN_FILENO, TCSANOW, &t) == -1)
	{
		perror("tcsetattr");
		exit(EXIT_FAILURE);
	}
}

void sendUserName(int sockFd)
{
	char username[256];
	char prompt[256];
	ssize_t numRead;
	size_t len;

	numRead = read(sockFd, prompt, sizeof(prompt) - 1);
	if (numRead <= 0)
	{
		fprintf(stderr, "Failed to read username prompt\n");
		exit(EXIT_FAILURE);
	}

	prompt[numRead] = '\0';

	printf("%s", prompt);

	fflush(stdout);

	if (fgets(username, sizeof(username), stdin) == NULL)
	{
		fprintf(stderr, "Failed to read username\n");
		exit(EXIT_FAILURE);
	}

	len = strlen(username);
	if (len > 0 && username[len - 1] == '\n')
		username[len - 1] = '\n';
	else
		strcat(username, "\n");

	if (write(sockFd, username, strlen(username)) == -1)
	{
		perror("write username");
		exit(EXIT_FAILURE);
	}
}

int main(int argc, char *argv[])
{
	int sockFd;
	struct sockaddr_in servAddr;
	char buf[BUF_SIZE];
	ssize_t numRead;
	fd_set readfds;
	int maxfd;
	char *serverIP;

	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s <server-ip>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	serverIP = argv[1];

	sockFd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockFd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	memset(&servAddr, 0, sizeof(servAddr));
	servAddr.sin_family = AF_INET;
	servAddr.sin_port = htons(8888);

	//convert IP address string to binary form
	if (inet_pton(AF_INET, serverIP, &servAddr.sin_addr) <= 0)
	{
		fprintf(stderr, "Invalid address: %s\n", serverIP);
		exit(EXIT_FAILURE);
	}

	if (connect(sockFd, (struct sockaddr *) &servAddr, sizeof(servAddr)) == -1)
	{
		perror("connect");
		exit(EXIT_FAILURE);
	}

	printf("Connected to server\n");

	sendUserName(sockFd);

	setRawMode();

	maxfd = (STDIN_FILENO > sockFd) ? STDIN_FILENO : sockFd;

	//main relay loop transfers data bidirectionally
	for (;;)
	{
		FD_ZERO(&readfds);
		FD_SET(STDIN_FILENO, &readfds);
		FD_SET(sockFd, &readfds);

		if (select(maxfd + 1, &readfds, NULL, NULL, NULL) == -1)
		{
			if (errno == EINTR)
				continue;
			perror("select");
			break;
		}

		if (FD_ISSET(STDIN_FILENO, &readfds))
		{
			numRead = read(STDIN_FILENO, buf, BUF_SIZE);
			if (numRead <= 0)
				break;

			if (write(sockFd, buf, numRead) != numRead)
			{
				perror("write to server");
				break;
			}
		}

		if (FD_ISSET(sockFd, &readfds))
		{
			numRead = read(sockFd, buf, BUF_SIZE);
			if (numRead <= 0)
			{
				printf("\nDisconnected from server\n");
				break;
			}

			if (write(STDOUT_FILENO, buf, numRead) != numRead)
			{
				perror("write to stdout");
				break;
			}
		}
	}

	close(sockFd);

	return EXIT_SUCCESS;
}




