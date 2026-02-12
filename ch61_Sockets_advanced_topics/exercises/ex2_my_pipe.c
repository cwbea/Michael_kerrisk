#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

int my_pipe(int pipefd[2])
{
	int sockfd[2];
	int result;

	result = socketpair(AF_UNIX, SOCK_STREAM, 0, sockfd);
	if (result == -1)
	{
		return -1;
	}

	//sockfd[0] can only receive not send
	if (shutdown(sockfd[0], SHUT_WR) == -1)
	{
		close(sockfd[0]);
		close(sockfd[1]);
		return -1;
	}

	//sockfd[1] can only send data, not receive
	if (shutdown(sockfd[1], SHUT_RD) == -1)
	{
		close(sockfd[0]);
		close(sockfd[1]);
		return -1;
	}

	//assign file descriptors to match pipe semantics
	pipefd[0] = sockfd[0];
	pipefd[1] = sockfd[1];

	return 0;
}


