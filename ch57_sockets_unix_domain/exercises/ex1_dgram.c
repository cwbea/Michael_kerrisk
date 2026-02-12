#include <sys/socket.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <time.h>


#define SOCKET_PATH "/tmp/dgram_demo.sock"
#define BUF_SIZE 1024		//size of each  msg (datagram) we'll send (1kB)

int setup_receiver_socket()
{
	int sockfd;
	struct sockaddr_un addr;

	//avoid address already in use error
	unlink(SOCKET_PATH);

	//create datagram socket
	sockfd = socket(AF_UNIX, SOCK_DGRAM, 0);
	if (sockfd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	//setup the address structure
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);
	addr.sun_path[sizeof(addr.sun_path) - 1] = '\0';

	//bind the socket to the filesystem path
	if (bind(sockfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1)
	{
		perror("bind");
		exit(EXIT_FAILURE);
	}

	return sockfd;
}

int setup_sender_socket()
{
	int sockfd;
	struct sockaddr_un addr;

	//sender datagram socket for sending - it doesn't need to bind
	//the OS assigns it an address automatically
	sockfd = socket(AF_UNIX, SOCK_DGRAM, 0);
	if (sockfd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}
	
	//set up the receiver's address
	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SOCKET_PATH, sizeof(addr.sun_path) - 1);

	//connect to the reciever's socket (for convinience, not required for datagrams)
	//it doesnt establish a connection, it just sets default destination so we 
	//can use send() instead of specifying destination with sendto() everytime
	if (connect(sockfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1)
	{
		perror("connect");
		exit(EXIT_FAILURE);
	}

	return sockfd;
}

//reads datagrams slowly to cause backlog
void receiver_process()
{
	int sockfd;
	char buffer[BUF_SIZE];
	int msg_count = 0;

	//create and bind the socket
	sockfd = setup_receiver_socket();

	printf("[RECEIVER] Started. Reading datagrams slowly...\n");
	printf("[RECEIVER] Socket buffer will up, causing sender to block.\n\n");

	while (1)
	{
		//read one datagram from the socket
		ssize_t num_read = recv(sockfd, buffer, BUF_SIZE, 0);
		if (num_read == -1)
		{
			perror("recv");
			break;
		}

		msg_count++;
		printf("[RECEIVER] Read message #%d (%zd bytes)\n", msg_count, num_read);

		//this is slow, makes the receiver read slowly,  causing msgs to pile up
		sleep(2);
	}

	close(sockfd);
	unlink(SOCKET_PATH);
}

//sender process - send datagrams rapidly to demonstrate blocking
void sender_process()
{
	int sockfd;
	char buffer[BUF_SIZE];
	int msg_count = 0;
	time_t start_time, current_time;

	//give receiver time to set up the socket
	sleep(1);

	sockfd = setup_sender_socket();

	printf("[SENDER] started. Sending datagrams rapidly...\n\n");

	//fill buffer with data
	memset(buffer, 'A', BUF_SIZE);

	start_time = time(NULL);

	while (1)
	{
		msg_count++;
		current_time = time(NULL);

		printf("[SENDER] Sending message #%d at T+%ld seconds...\n", 
			msg_count, (long)(current_time - start_time));

		//this send() will eventually BLOCK when receiver's buffer is full
		if (send(sockfd, buffer, BUF_SIZE, 0) == -1)
		{
			perror("send");
			break;
		}

		printf("[SENDER] Message #%d sent successfully.\n", msg_count);

		//no sleep here - send as fast as possible
	}

	close(sockfd);
}


int main()
{
	pid_t pid;

	printf("=== UNIX Domain Datagram Socket Blocking Demo ===\n");
	printf("This demonstrates that senders block when receivers are slow.\n\n");

	pid = fork();

	if (pid == -1)
	{
		perror("fork");
		exit(EXIT_FAILURE);
	}

	if (pid == 0)
	{
		sender_process();
		exit(EXIT_SUCCESS);
	}
	else
	{
		receiver_process();
		//wait for child to finish
		wait(NULL);
	}

	return 0;
}











