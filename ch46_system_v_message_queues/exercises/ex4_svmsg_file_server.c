#include "ex4_svmsg_file.h"

static int serverId;

static void grimReaper(int sig)
{
	(void) sig;

	int savedErrno = errno;

	while (waitpid(-1, NULL, WNOHANG) > 0)  //reap all dead child processes
		continue;

	errno = savedErrno;
}

static void serveRequest(const struct requestMsg *req)
{
	int fd;
	ssize_t numRead;
	struct responseMsg resp;

	//open the requested file for reading
	fd = open(req->pathname, O_RDONLY);
	if (fd == -1)
	{
		//if open fails, notify the client and exit
		resp.mtype = RESP_MT_FAILURE;
		snprintf(resp.data, sizeof(resp.data), "Couldn't open file");
		msgsnd(req->clientId, &resp, sizeof(resp.data), 0);
		errMsg("File open failed");
		exit(EXIT_FAILURE);
	}

	//send the file contents in chunks
	resp.mtype = RESP_MT_DATA;
	while ((numRead = read(fd, resp.data, RESP_MSG_SIZE)) > 0)
	{
		if (msgsnd(req->clientId, &resp, numRead, 0) == -1)
		{
			errMsg("Failed to send data to client");
			break;
		}
	}

	//signal end of file to the client
	resp.mtype = RESP_MT_END;
	msgsnd(req->clientId, &resp, 0, 0); //zero length msg
	close(fd);
}

//s.8
static void becomeDaemon(void)   
{
	pid_t pid = fork();
	if (pid < 0)
		errExit("fork");
	if (pid > 0)
		exit(EXIT_SUCCESS); //parent exits child continues
	
	if (setsid() == -1)         //create new session
		errExit("setsid");

	//redirect standard files to /dev/null
	if (freopen("/dev/null", "r", stdin) == NULL)
		errExit("freopen stdin");

	if (freopen("/dev/null", "w", stdout) == NULL)
		errExit("freopen stdout");

	if (freopen("/dev/null", "w", stderr) == NULL)
		errExit("freopen stderr");
}

//s.8 -> handler for SIGTERM and SIGINT
static void cleanupAndExit(int sig)
{
	unlink("/tmp/svmsg_server_id");  //remove file storing queue ID
	msgctl(serverId, IPC_RMID, NULL); //Delete msg queue
	syslog(LOG_INFO, "server shutting down...");

	//reinstall default signal action and raise the same signal again
	signal(sig, SIG_DFL);
	raise(sig);
}




int main(void)
{
	struct requestMsg req;
	pid_t pid;
	ssize_t msgLen;
	struct sigaction sa;

	becomeDaemon();

	openlog("svmsg_server", LOG_PID, LOG_DAEMON);

	//create the server msg queue
	serverId = msgget(IPC_PRIVATE, IPC_CREAT | S_IRUSR | S_IWUSR | S_IWGRP);
	if (serverId == -1)
		errExit("msgget");

	//write the msg queue ID (serverId) to a known file so clients can find it
	FILE *fp = fopen("/tmp/svmsg_server_id", "w");
	if (fp == NULL)
		errExit("fopen");
	fprintf(fp, "%d\n", serverId);
	fclose(fp);

	//install SIGCHLD handler to cleanup child processes
	//install handlers for SIGTERM, SIGINT
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = grimReaper;
	if (sigaction(SIGCHLD, &sa, NULL) == -1)
		errExit("sigaction");

	signal(SIGTERM, cleanupAndExit);
	signal(SIGINT, cleanupAndExit);

	//main server loop: handle incoming client requests
	for (;;)
	{
		msgLen = msgrcv(serverId, &req, REQ_MSG_SIZE, 0, 0);
		if (msgLen == -1)
		{
			if (errno == EINTR)
			{
				continue; //interrupted by SIGCHLD, restart
			}
			errMsg("msgrcv failed");
			break;
		}

		pid = fork(); //create child to serve this request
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
	}

	cleanupAndExit(0);
	exit(EXIT_SUCCESS);
}
	



	

		


