#include <stdio.h>
#include <stdlib.h>
#include <sys/epoll.h>
#include <string.h>
#include <unistd.h>

#define MAX_EVENTS 10

static void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

int main(void)
{
	int epfd;
	struct epoll_event events[MAX_EVENTS];
	int timeout_ms;
	int ready;

	epfd = epoll_create(1); //size ignored but must be greater than 0
	if (epfd == -1)
		errExit("epoll_create");

	printf("Created epoll instance with fd: %d\n", epfd);
	printf("Interest list is empty (no file descriptors registered)\n");

	printf("Test 1: epoll_wait() with timeout = 0 (non-blocking poll)\n");
	ready = epoll_wait(epfd, events, MAX_EVENTS, 0);
	if (ready == -1)
	{
		perror("epoll_wait");
	}
	else
	{
		printf("Result: %d events ready\n", ready);
	}

	timeout_ms = 2000; //2 seconds
	printf("\nTest 2: epoll_wait() with timeout = %d ms\n", timeout_ms);
	printf("Waiting...\n");
	ready = epoll_wait(epfd, events, MAX_EVENTS, timeout_ms);
	if (ready == -1)
	{
		perror("epoll_wait");
	}
	else
	{
		printf("Result: %d events ready (returned after timeout)\n", ready);
	}

	printf("\nTest 3: epoll_wait() with timeout = -1 (infinite wait)\n");
	printf("WARNING: This would block forever!\n");
	printf("Not executed - would require signal to interrupt\n");

	close(epfd);
	printf("\nClosed epoll instance\n");

	return EXIT_SUCCESS;
}



