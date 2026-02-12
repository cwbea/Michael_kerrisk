#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/select.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

#define MAX_MSG_SIZE 256
#define PROJ_ID 'M'
#define KEY_PATH "/tmp"

struct mq_msg
{
	long mtype;
	char mtext[MAX_MSG_SIZE];
};

static int msqid;
static pid_t child_pid;
static int pfd[2];

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

static void cleanup_handler(int sig)
{
	(void) sig;

	if (child_pid > 0)
	{
		kill(child_pid, SIGTERM);
	}

	msgctl(msqid, IPC_RMID, NULL);

	write(STDOUT_FILENO, "\nCleaning up and exiting...\n", 28);
	
	_exit(EXIT_SUCCESS);
}

void child_mq_reader(int write_fd, int mq_id)
{
	struct mq_msg msg;
	ssize_t num_bytes;

	for (;;)
	{
		num_bytes = msgrcv(mq_id, &msg, MAX_MSG_SIZE, 0, 0);
		if (num_bytes == -1)
		{
			if (errno == EINTR)
			{
				continue;
			}

			if (errno == EIDRM)
			{
				_exit(EXIT_SUCCESS);
			}

			_exit(EXIT_SUCCESS);
		}

		msg.mtext[num_bytes] = '\0';

		if (write(write_fd, msg.mtext, strlen(msg.mtext)) == -1)
		{
			_exit(EXIT_FAILURE);
		}
	}
}


int create_message_queue(void)
{
	key_t key;
	int qid;

	key = ftok(KEY_PATH, PROJ_ID);
	if (key == -1)
	{
		errExit("ftok");
	}

	qid = msgget(key, IPC_CREAT | 0666);
	if (qid == -1)
	{
		errExit("msgget");
	}

	return qid;
}

void set_nonblocking(int fd)
{
	int flags;

	flags = fcntl(fd, F_GETFL);
	if (flags == -1)
	{
		errExit("fcntl-F_GETFL");
	}

	flags |= O_NONBLOCK;

	if (fcntl(fd, F_SETFL, flags) == -1)
	{
		errExit("fcntl-F_SETFL");
	}

}

int main(void)
{
	fd_set readfds;
	int ready;
	int nfds;
	struct sigaction sa;
	char terminal_buf[256];
	char pipe_buf[MAX_MSG_SIZE];
	ssize_t num_read;

	printf("Message Queue and Terminal Monitor\n");
	printf("- - - - - -- - - - - - - - - - - - - - -\n");

	printf("Send messages to queue using another terminal:\n");
	printf("Key path: %s, Project ID: %c\n", KEY_PATH, PROJ_ID);

	printf("Type text here for terminal input.\n");

	printf("Press Ctrl+C to exit.\n\n");

	msqid = create_message_queue();

	printf("Message queue created with ID: %d\n\n", msqid);

	if (pipe(pfd) == -1)
	{
		errExit("pipe");
	}

	set_nonblocking(pfd[0]);

	child_pid = fork();

	if (child_pid == -1)
	{
		errExit("fork");
	}

	if (child_pid == 0)
	{
		close(pfd[0]);
		child_mq_reader(pfd[1], msqid);
		_exit(EXIT_SUCCESS);
	}

	close(pfd[1]);

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = cleanup_handler;

	if (sigaction(SIGINT, &sa, NULL) == -1)
	{
		errExit("sigaction");
	}

	for (;;)
	{
		FD_ZERO(&readfds);
		FD_SET(STDIN_FILENO, &readfds);
		FD_SET(pfd[0], &readfds);

		nfds = (STDIN_FILENO > pfd[0]) ? STDIN_FILENO + 1 : pfd[0] + 1;

		ready = select(nfds, &readfds, NULL, NULL, NULL);
		if (ready == -1)
		{
			if (errno == EINTR)
			{
				continue;
			}

			errExit("select");
		}

		if (FD_ISSET(STDIN_FILENO, &readfds))
		{
			num_read = read(STDIN_FILENO, terminal_buf, 
					sizeof(terminal_buf) - 1);
			
			if (num_read == -1)
			{
				errExit("read-stdin");
			}

			if (num_read == 0)
			{
				printf("Terminal closed (EOF)\n");
				break;
			}

			terminal_buf[num_read] = '\0';

			printf("[TERMINAL INPUT]: %s", terminal_buf);
		}

		if (FD_ISSET(pfd[0], &readfds))
		{
			for (;;)
			{
				num_read = read(pfd[0], pipe_buf, sizeof(pipe_buf) - 1);
				if (num_read == -1)
				{
					if (errno == EAGAIN)
					{
						break;
					}

					errExit("read-pipe");
				}

				if (num_read == 0)
				{
					printf("Child process closed pipe\n");
					goto cleanup;
				}

				pipe_buf[num_read] = '\0';

				printf("[MESSAGE QUEUE]: %s\n", pipe_buf);
			}
		}
	}

cleanup:

	kill(child_pid, SIGTERM);
	wait(NULL);
	if (msgctl(msqid, IPC_RMID, NULL) == -1)
	{
		errExit("msgctl");
	}

	printf("Cleanup complete. Exiting.\n");

	return EXIT_SUCCESS;
}







		

