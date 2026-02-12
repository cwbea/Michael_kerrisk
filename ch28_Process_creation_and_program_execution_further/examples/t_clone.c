#define _GNU_SOURCE
#include <signal.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sched.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

#ifndef CHILD_SIG
#define CHILD_SIG SIGUSR1

#endif

static int childFunc(void *arg)
{
	if (close(*((int *) arg)) == -1)
		perror("close"), exit(EXIT_FAILURE);

	return 0;
}



int main(int argc, char *argv[])
{
	const int STACK_SIZE = 65536;
	char *stack;
	char *stackTop;
	int s;
	int fd;
	int flags;

	//open dev/null for read/write
	fd = open("/dev/null", O_RDWR);
	if (fd == -1)
		perror("open"), exit(EXIT_FAILURE);

	flags = (argc > 1) ? CLONE_FILES : 0;

	//allocate memory for child's stack
	stack = malloc(STACK_SIZE);
	if (stack == NULL)
		perror("malloc"), exit(EXIT_FAILURE);
	stackTop = stack + STACK_SIZE;  //stack grows downward

	//ignore CHILD_SIG in parent if its not 0 or SIGCHLD
	if (CHILD_SIG != 0 && CHILD_SIG != SIGCHLD)
		if (signal(CHILD_SIG, SIG_IGN) == SIG_ERR)
			perror("signal"), exit(EXIT_FAILURE);

	//create child using clone()
	if (clone(childFunc, stackTop, flags | CHILD_SIG, (void *) &fd) == -1)
		perror("clone"), exit(EXIT_FAILURE);

	//parent waits for child to terminate
	if (waitpid(-1, NULL, (CHILD_SIG != SIGCHLD) ? __WCLONE : 0) == -1)
		perror("waitpid"), exit(EXIT_FAILURE);

	printf("child has terminated\n");

	//check if closing file descriptor in child affected parent
	s = write(fd, "x", 1);
	if (s == -1 && errno == EBADF)
		printf("file descriptor %d has been closed\n", fd);
	
	else if (s == -1)
		printf("write() on filde descriptor %d failed unexpectedly (%s)\n",
				fd, strerror(errno));

	else 
		printf("write() on file descriptor %d succeeded\n", fd);

	free(stack);

	exit(EXIT_SUCCESS);
}
	


