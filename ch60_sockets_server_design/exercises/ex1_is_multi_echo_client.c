#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netdb.h>
#include <time.h>

#define BUF_SIZE 1024
#define SERVICE "echo"  //"echo"
#define DEFAULT_NUM_CLIENTS 10
#define DEFAULT_NUM_MESSAGES 5

static volatile sig_atomic_t childrenActive = 0;
static volatile sig_atomic_t childrenSucceeded = 0;
static volatile sig_atomic_t childrenFailed = 0;

static void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

static void sigchldHandler(int sig)
{
	(void)sig;
	int savedErrno = errno;
	int status;
	pid_t pid;

	while ((pid = waitpid(-1, &status, WNOHANG)) > 0)
	{
		if (childrenActive > 0)
			childrenActive--;

		if (WIFEXITED(status))
		{
			if (WEXITSTATUS(status) == EXIT_SUCCESS)
				childrenSucceeded++;
			else
				childrenFailed++;
		}
		else
		{
			//child terminated abnormally
			childrenFailed++;
		}
	}

	errno = savedErrno;
}


static int connectToServer(const char *host)
{
	struct addrinfo hints, *result, *rp;
	int sfd;

	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;

	int s = getaddrinfo(host, SERVICE, &hints, &result);
	if (s != 0)
	{
		fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
		return -1;
	}
	
	for (rp = result; rp != NULL; rp = rp->ai_next)
	{
		sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
		if (sfd == -1)
			continue;

		if (connect(sfd, rp->ai_addr, rp->ai_addrlen) != -1)
			break;

		close(sfd);
	}

	freeaddrinfo(result);

	if (rp == NULL)
		return -1;

	return sfd;
}


//function for a single client process
static void runClient(int clientId, const char *host, int numMessages)
{
	int sfd;
	char sendBuf[BUF_SIZE];
	char recvBuf[BUF_SIZE];
	ssize_t numRead, totalSent;
	int errors = 0;

	printf("[Client %d] Starting...\n", clientId);

	sfd = connectToServer(host);
	if (sfd == -1)
	{
		fprintf(stderr, "[Client %d] Failed to connect\n", clientId);
		_exit(EXIT_FAILURE);
	}

	printf("[Client %d] Connected\n", clientId);

	for (int i = 0; i < numMessages; i++)
	{
		snprintf(sendBuf, BUF_SIZE, "Client %d, Message %d\n", clientId, i + 1);
		size_t len = strlen(sendBuf);

		totalSent = 0;

		//handle partial writes
		while (totalSent < (ssize_t)len)
		{
			ssize_t sent = write(sfd, sendBuf + totalSent, len - totalSent);
			if (sent == -1)
			{
				fprintf(stderr, "[Client %d] Write error: %s\n",
						clientId, strerror(errno));
				errors++;
				break;
			}

			totalSent += sent;
		}

		//if msg not fully sent, skip reading response
		if (totalSent < (ssize_t)len)
			continue;


		ssize_t totalRead = 0;

		while (totalRead < (ssize_t)len)
		{
			numRead = read(sfd, recvBuf + totalRead, len - totalRead);
			if (numRead == -1)
			{
				fprintf(stderr, "[Client %d] Read error: %s\n",
						clientId, strerror(errno));
				errors++;
				break;
			}

			if (numRead == 0)
			{
				fprintf(stderr, "[Client %d] Server closed connection\n",
					       	clientId);
				break;
			}

			totalRead += numRead;
		}

		if (totalRead < (ssize_t)len)
			continue;

		if (memcmp(sendBuf, recvBuf, len) != 0)
		{
			fprintf(stderr, "[Client %d] Echo mismatch!\n", clientId);
			fprintf(stderr, " Sent: %s", sendBuf);
			fprintf(stderr, " Recv: %.*s", (int)len, recvBuf);
			errors++;
		}
		else
		{
			printf("[Client %d] Message %d echoed correctly\n", clientId,
					i + 1);
		}
	}

	close(sfd);

	if (errors > 0)
	{
		printf("[Client %d] Finished with %d errors\n", clientId, errors);
		exit(EXIT_FAILURE);
	}
	else
	{
		printf("[Client %d] Completed successfully\n", clientId);
		exit(EXIT_SUCCESS);
	}
}

int main(int argc, char *argv[])
{
	char *host = "localhost";
	int numClients = DEFAULT_NUM_CLIENTS;
	int numMessages  = DEFAULT_NUM_MESSAGES;
	time_t startTime, endTime;
	struct sigaction sa;
	sigset_t blockMask, emptyMask;

	if (argc > 1)
		host = argv[1];
	
	if (argc > 2)
		numClients = atoi(argv[2]);

	if (argc > 3)
		numMessages = atoi(argv[3]);

	printf("====Multi-Client Echo Server Test =====\n");
	printf("Host: %s\n", host);
	printf("Number of clients: %d\n", numClients);
	printf("Messages per client: %d\n", numMessages);
	printf("====================================\n\n");

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sigchldHandler;
	if (sigaction(SIGCHLD, &sa, NULL) == -1)
		errExit("sigaction");

	//block SIGCHLD before forking to avoid race conditions
	sigemptyset(&blockMask);
	sigaddset(&blockMask, SIGCHLD);
	if (sigprocmask(SIG_BLOCK, &blockMask, NULL) == -1)
		errExit("sigprocmask");

	sigemptyset(&emptyMask);

	startTime = time(NULL);

	//fork multiple client processes quickly without delays
	for (int i = 0; i < numClients; i++)
	{
		pid_t pid = fork();

		if (pid == -1)
		{
			fprintf(stderr, "Fork failed for client %d: %s\n", i + 1,
					strerror(errno));
			childrenFailed++;
			continue;
		}

		if (pid == 0)
		{
			//unblock SIGCHLD and run client
			if (sigprocmask(SIG_UNBLOCK, &blockMask, NULL) == -1)
				errExit("sigprocmask - child");

			runClient(i + 1, host, numMessages);
		}

		//parent - track active children
		childrenActive++;
	}

	printf("\n[Parent] Waiting for %d clients to finish...\n", (int)childrenActive);

	while (childrenActive > 0)
	{
		sigsuspend(&emptyMask);

		printf("[Parent] %d clients still active, %d succeeded, %d failed\n",
				(int)childrenActive, (int)childrenSucceeded, 
				(int)childrenFailed);

	}

	//unblock SIGCHLD now that we're done
	if (sigprocmask(SIG_UNBLOCK, &blockMask, NULL) == -1)
		errExit("sigprocmask - unblock");

	endTime = time(NULL);

	printf("\n=======Test Results========\n");
	printf("Successful clients: %d\n", (int)childrenSucceeded);
	printf("Failed clients: %d\n", (int)childrenFailed);
	printf("Total clients: %d\n", numClients);
	printf("Total time: %ld seconds\n", (long)(endTime - startTime));
	printf("=====================================\n");

	return (childrenFailed > 0) ? EXIT_FAILURE : EXIT_SUCCESS;
}

	



