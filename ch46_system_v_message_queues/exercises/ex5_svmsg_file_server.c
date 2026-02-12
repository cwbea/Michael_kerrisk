#include "ex5_svmsg_file.h"

void errMsg(const char *format, ...)
{
	int savedErrno = errno;
	va_list args;
	va_start(args, format);

	//print custom msg to stderr
	vfprintf(stderr, format, args);
	va_end(args);

	//append system error msg
	if (savedErrno != 0)
	{
		fprintf(stderr, ": %s", strerror(savedErrno));
	}

	fprintf(stderr, "\n");

}


static void grimReaper(int sig)
{
	(void) sig;

	int savedErrno = errno; //save errno, as waitpid may change it

	while (waitpid(-1, NULL, WNOHANG) > 0)
		continue;

	errno = savedErrno;
}

static void serveRequest(const struct requestMsg *req)
{
	int fd;
	ssize_t numRead;
	struct responseMsg resp;

	fd = open(req->pathname, O_RDONLY);
	if (fd == -1)
	{
		//if the file couldn't be opened notify the client
		resp.mtype = RESP_MT_FAILURE;
		snprintf(resp.data, sizeof(resp.data), "Couldn't open file");
		
		while (msgsnd(req->clientId, &resp, 
				strlen(resp.data) + 1, 0) == -1)
		{
			if (errno != EINTR)
			{
				perror("msgsnd - failure response");
				exit(EXIT_FAILURE);
			}
		}
		exit(EXIT_FAILURE);
	}

	//read and send file contents in chunks
	resp.mtype = RESP_MT_DATA;
	while ((numRead = read(fd, resp.data, RESP_MSG_SIZE)) > 0)
	{
		while (msgsnd(req->clientId, &resp, numRead, 0) == -1)
		{
			if (errno != EINTR)
			{
				perror("msgsnd - data response");
				close(fd);
				exit(EXIT_FAILURE);
			}
		}
	}

	//if read failed (not EOF)
	if (numRead == -1)
		perror("read");


	//send an EOF message so client knows transmission is complete
	resp.mtype = RESP_MT_END;
	
	while (msgsnd(req->clientId, &resp, 0, 0) == -1)
	{
		if (errno != EINTR)
		{
			perror("msgsnd - end response");
			break;
		}
	}
	close(fd);
}


int main(void)
{
	int serverId;
	struct sigaction sa;
	struct requestMsg req;
	ssize_t msgLen;

	//create a msg queue for the server
	serverId = msgget(SERVER_KEY, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR |
			  S_IWGRP);
	if (serverId == -1)
	{
		perror("msgget - server queue creation failed");
		exit(EXIT_FAILURE);
	}

	printf("Server message queue created successfully with ID: %d\n", serverId);

	//setup SIGCHLD handler to clean up child processes
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = grimReaper;

	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	printf("Signal handler for SIGCHLD installed successfully.\n");

	for (;;)
	{
		msgLen = msgrcv(serverId, &req, REQ_MSG_SIZE, 0, 0);
		if (msgLen == -1)
		{
			if (errno == EINTR)
				continue;
			errMsg("msgrcv failed");
			break;
		}

		pid_t pid = fork();
		if (pid == -1)
		{
			errMsg("fork failed");
			break;
		}

		if (pid == 0)
		{
			serveRequest(&req);
			_exit(EXIT_SUCCESS);
		}

		//parent loop back to wait for next request
	}
}


			  
