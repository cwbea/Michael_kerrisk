#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/epoll.h>
#include <errno.h>
#include <string.h>

#define NUM_PIPES 5
#define NUM_ITERATIONS 15

int main(void)
{
	int epfd;
	int pipefds[NUM_PIPES][2];
	struct epoll_event ev;
	struct epoll_event ready_ev;
	int i, j, nready;

	epfd = epoll_create1(0);
	if (epfd == -1)
	{
		perror("epoll_create");
		exit(EXIT_FAILURE);
	}

	printf("Creating %d pipes and adding write ends to epoll...\n\n", NUM_PIPES);

	//create pipes and add write ends to epoll (write ends are always ready)
	for (i = 0; i < NUM_PIPES; i++)
	{
		if (pipe(pipefds[i]) == -1)
		{
			perror("pipe");
			exit(EXIT_FAILURE);
		}

		ev.events = EPOLLOUT;
		ev.data.fd = pipefds[i][1];

		if (epoll_ctl(epfd, EPOLL_CTL_ADD, pipefds[i][1], &ev) == -1)
		{
			perror("epoll_ctl");
			exit(EXIT_FAILURE);
		}

		printf("Pipe %d: read_fd=%d, write_fd=%d (added write_fd to epoll)\n",
			i, pipefds[i][0], pipefds[i][1]);

	}

	printf("\n");
	printf("Order of fds added to epoll: ");
	for (i = 0; i < NUM_PIPES; i++)
	{
		printf("%d ", pipefds[i][1]);
	}

	printf("\n\n");

	printf("Calling epoll_wait() %d times with maxevents=1:\n", NUM_ITERATIONS);
	printf("(No I/O performed between calls)\n\n");

	for (j = 0; j < NUM_ITERATIONS; j++)
	{
		nready = epoll_wait(epfd, &ready_ev, 1, 0);
		if (nready == -1)
		{
			perror("epoll_wait");
			exit(EXIT_FAILURE);
		}
		
		else if (nready == 0)
		{
			printf("Iteration %2d: No descriptors ready (unexpected!)\n", j+1);
		}

		else
		{
			//find which pipe this fd belongs to
			int pipe_num = -1;
			for (i = 0; i < NUM_PIPES; i++)
			{
				if (pipefds[i][1] == ready_ev.data.fd)
				{
					pipe_num = i;
					break;
				}
			}
			
			printf("Iteration %2d: fd=%d (pipe %d) is ready\n",
				j + 1, ready_ev.data.fd, pipe_num);
		}
	}

	printf("\n");

	close(epfd);

	for (i = 0; i < NUM_PIPES; i++)
	{
		close(pipefds[i][0]);
		close(pipefds[i][1]);
	}

	exit(EXIT_SUCCESS);
}












	


