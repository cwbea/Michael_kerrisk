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
#define DEFAULT_SERVICE "echo"
#define DEFAULT_NUM_CLIENTS 10
#define DEFAULT_NUM_MESSAGES 5

static volatile sig_atomic_t childrenActive = 0;
static volatile sig_atomic_t childrenSucceeded = 0;
static volatile sig_atomic_t childrenFailed = 0;

static void printUsage(const char *progName)
{
	fprintf(stderr, "Usage: %s [host] [port] [numClients] [numMessages] [message]\n\n", 
			progName);
	fprintf(stderr, "Multi-client echo server testing tool\n\n");
	fprintf(stderr, "Parameters:\n");
	fprintf(stderr, "host 	 	-Server hostname or IP address "
		       "(default: localhost)\n");
	fprintf(stderr, "port 	 	-Server port number or service name "
		       "(default: echo\n");
	fprintf(stderr, "numClients 	-Number of concurrent clients (default: %d)\n\n",
			DEFAULT_NUM_CLIENTS);
	fprintf(stderr, "message 	-Custom message template "
			"(default: \"Client %%d, Message %%d\")\n");
	fprintf(stderr, "		-Use %%c for client ID and %%m "
			"for message number\n\n");
	fprintf(stderr, "Examples:\n");
	fprintf(stderr, " %s				-Use all defaults\n", progName);
	fprintf(stderr, " %s localhost 8080		-Connect to localhost:8080\n", 
			progName);
	fprintf(stderr, " %s 192.168.1.100 7777 20 10	-20 clients, 10 messages each\n",
			progName);
	fprintf(stderr, " %s localhost echo 5 3		-Use echo service, 5 clients, "
			"3 messages\n", progName);
	fprintf(stderr, " %s localhost 8080 5 3\"Hello %%c-%%m\" "
			"-Custom message format\n\n", progName);
	fprintf(stderr, "Options:\n");
	fprintf(stderr, " help, -h, --help		-Display this help message\n");
}

static void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

static void sigchldHandler(int sig)
{
	(void) sig;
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
	}

	errno = savedErrno;
}

static int connectToServer(const char *host, const char *port)
{
	struct addrinfo hints, *result, *rp;
	int sfd;

	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;

	int s = getaddrinfo(host, port, &hints, &result);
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

static void runClient(int clientId, const char *host, const char *port, int numMessages,
		const char *messageTemplate)
{
	int sfd;

	char sendBuf[BUF_SIZE];
	char recvBuf[BUF_SIZE];
	
	char formattedMsg[BUF_SIZE];

	ssize_t numRead, totalSent;

	int errors = 0;

	printf("[Client %d] Starting...\n", clientId);

	sfd = connectToServer(host, port);
	if (sfd == -1)
	{
		fprintf(stderr, "[Client %d] Failed to connect\n", clientId);
		_exit(EXIT_FAILURE);
	}

	printf("[Client %d] Connected\n", clientId);

	for (int i = 0; i < numMessages; i++)
	{
		//build formatted message by expanding template
		const char *src = messageTemplate;
		char *dst = formattedMsg;
		size_t remaining = BUF_SIZE - 1;

		//replace %c and %m tokens
		while (*src && remaining > 0)
		{
			if (*src == '%' && *(src + 1))
			{
				if (*(src + 1) == 'c')
				{
					int written = snprintf(dst, remaining, "%d", 
							clientId);
					dst += written;
					remaining -= written;
					src += 2;
				}
				
				
				else if (*(src + 1) == 'm')
				{
					int written = snprintf(dst, remaining, "%d", 
							i + 1);
					dst += written;
					remaining -= written;
					src += 2;
				}

				else if (*(src + 1) == '%')
				{
					*dst++ = '%';
					remaining--;
					src += 2;
				}
				else
				{
					*dst++ = *src++;
					remaining--;
				}
			}

			else
			{
				*dst++ = *src++;
				remaining--;
			}
		}

		//append newline and copy into send buffer
		//BUF_SIZE - 2 leaves space for \n and \0
		snprintf(sendBuf, BUF_SIZE, "%.*s\n", BUF_SIZE - 2, formattedMsg);

		size_t len = strlen(sendBuf);
					
		totalSent = 0;

		//write entire message (handle partial writes)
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
		
		//memcmp compares exact bytes
		//strcmp stops at '\0', network data is not guaranteed to be strings
		if (memcmp(sendBuf, recvBuf, len) != 0)
		{
			fprintf(stderr, "[Client %d] Echo mismatch!\n", clientId);
			fprintf(stderr, " Sent: %s", sendBuf);
			fprintf(stderr, " Recv: %.*s", (int)len, recvBuf);
			errors++;
		}
		else
		{
			printf("[Client %d] Message %d echoed correctly\n", clientId, i + 1);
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
	//default parameters 
	char *host = "localhost";
	char *port = DEFAULT_SERVICE;
	int numClients = DEFAULT_NUM_CLIENTS;
	int numMessages = DEFAULT_NUM_MESSAGES;
	char *messageTemplate = "Client %c, Message %m";

	time_t startTime, endTime;

	struct sigaction sa;
	sigset_t blockMask, emptyMask;

	if (argc > 1 && (strcmp(argv[1], "help") == 0 || 
	   strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0))
	{
		printUsage(argv[0]);
		exit(EXIT_SUCCESS);
	}

	if (argc > 1) host = argv[1];
	if (argc > 2) port = argv[2];
	if (argc > 3) numClients = atoi(argv[3]);
	if (argc > 4) numMessages = atoi(argv[4]);
	if (argc > 5) messageTemplate = argv[5];

	if (numClients <= 0 || numMessages <= 0)
	{
		fprintf(stderr, "Error: Invalid numeric parameters\n\n");
		printUsage(argv[0]);
		exit(EXIT_FAILURE);
	}

	//print test configuration
	printf("=====Multi-Client Echo Server Test =========\n");
	printf("Host: %s\n", host);
	printf("Port: %s\n", port);
	printf("Number of clients: %d\n", numClients);
	printf("Messages per clients: %d\n", numMessages);
	printf("Message template: %s\n", messageTemplate);
	printf("========================================\n\n");

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sigchldHandler;
	if (sigaction(SIGCHLD, &sa, NULL) == -1)
		errExit("sigaction");

	sigemptyset(&blockMask);
	sigaddset(&blockMask, SIGCHLD);
	if (sigprocmask(SIG_BLOCK, &blockMask, NULL) == -1)
		errExit("sigprocmask");

	//used for sigsuspend
	sigemptyset(&emptyMask);

	startTime = time(NULL);

	for (int i = 0; i < numClients; i++)
	{
		pid_t pid = fork();

		if (pid == -1)
		{
			fprintf(stderr, "Fork failed for client %d: %s\n",
				i + 1, strerror(errno));
			childrenFailed++;
			continue;
		}

		if (pid == 0)
		{
			if (sigprocmask(SIG_UNBLOCK, &blockMask, NULL) == -1)
				errExit("sigprocmask - child");

			runClient(i + 1, host, port, numMessages, messageTemplate);
		}

		//parent increments active child count
		childrenActive++;
	}

	printf("\n[Parent] waiting for %d clients to finish...\n", (int)childrenActive);

	while (childrenActive > 0)
	{
		sigsuspend(&emptyMask);

		printf("[Parent] %d clients still active, %d succeeded, %d failed\n",
			(int)childrenActive, (int)childrenSucceeded, 
			(int)childrenFailed);
	}

	//unblock SIGCHLD now that all children are done
	if (sigprocmask(SIG_UNBLOCK, &blockMask, NULL) == -1)
		errExit("sigprocmask - unblock");

	endTime = time(NULL);

	printf("\n===========Test Results=============\n");
	printf("Successful clients: %d\n", (int)childrenSucceeded);
	printf("Failed clients: %d\n", (int)childrenFailed);
	printf("Total clients: %d\n", numClients);
	printf("Total time: %ld seconds\n", (long)(endTime - startTime));

	return (childrenFailed > 0) ? EXIT_FAILURE : EXIT_SUCCESS;
}






		
	
	

