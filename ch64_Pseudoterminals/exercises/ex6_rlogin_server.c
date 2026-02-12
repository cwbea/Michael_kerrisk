#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <utmp.h>
#include <paths.h>
#include <pwd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include "pty_fork.h"
#include "pty_master_open.h"
#include "tlpi_hdr.h"

#define PORT 8888
#define BACKLOG 5
#define BUF_SIZE 1024
#define USERNAME_MAX 32
#define HOSTNAME_MAX 256

void sigchldHandler(int sig)
{
	(void) sig;
	
	int savedErrno = errno;

	while(waitpid(-1, NULL, WNOHANG) > 0)
		continue;

	errno = savedErrno;
}

//extract PTY slave device name from full path
//returns pointer to device name without /dev/prefix
char *ptyDevName(const char *slaveName)
{
	char *p;

	p = strchr(slaveName, '/');

	return (p != NULL) ? p + 1 : (char *) slaveName;
}

//update utmp file with login record
//creates entry marking user as logged in
void updateUtmp(const char *username, const char *ptyName, const char *host, pid_t pid)
{
	struct utmp ut;

	memset(&ut, 0, sizeof(struct utmp));
	ut.ut_type = USER_PROCESS;
	ut.ut_pid = pid;

	strncpy(ut.ut_user, username, sizeof(ut.ut_user));
	strncpy(ut.ut_line, ptyName, sizeof(ut.ut_line));
	strncpy(ut.ut_host, host, sizeof(ut.ut_host));
	
	ut.ut_tv.tv_sec = time(NULL);

	//open utmp file for writing
	setutent();
	//write utmp entry to file
	pututline(&ut);
	//close utmp file
	endutent();
}

//update wtmp file with login record
//permanently logs login event for accounting
void updateWtmp(const char *username, const char *ptyName, const char *host, pid_t pid)
{
	struct utmp ut;

	memset(&ut, 0, sizeof(struct utmp));
	ut.ut_type = USER_PROCESS;
	ut.ut_pid = pid;
	strncpy(ut.ut_user, username, sizeof(ut.ut_user));
	strncpy(ut.ut_line, ptyName, sizeof(ut.ut_line));
	strncpy(ut.ut_host, host, sizeof(ut.ut_host));	
	ut.ut_tv.tv_sec = time(NULL);

	//append entry to wtmp file
	updwtmp(_PATH_WTMP, &ut);
}


//update lastlog file with login information
//records last login time for user
void updateLastlog(const char *username, const char *ptyName, const char *host)
{
	struct lastlog ll;
	struct passwd *pw;
	int fd;
	off_t offset;

	pw = getpwnam(username);
	if (pw == NULL)
		return;

	memset(&ll, 0, sizeof(struct lastlog));
	ll.ll_time = time(NULL);
	strncpy(ll.ll_line, ptyName, sizeof(ll.ll_line));
	strncpy(ll.ll_host, host, sizeof(ll.ll_host));

	//open lastlog file for writing
	fd = open(_PATH_LASTLOG, O_RDWR);
	if (fd == -1)
	{
		perror("open lastlog");
		return;
	}

	//calculate offset for user's lastlog entry
	//each entry is indexed by UID
	offset = (off_t) pw->pw_uid * sizeof(struct lastlog);

	//seek to user's lastlog entry position
	if (lseek(fd, offset, SEEK_SET) == -1)
	{
		perror("lseek lastlog");
		close(fd);
		return;
	}

	//write lastlog entry to file
	if (write(fd, &ll, sizeof(struct lastlog)) == -1)
	{
		perror("write lastlog");
	}

	close(fd);
}

//remove login entry from utmp file
//marks user as logged out
void removeUtmp(const char *ptyName, pid_t pid)
{
	struct utmp ut;

	//open file for reading
	setutent();

	while (1)
	{
		//read next entry
		struct utmp *utp = getutent();

		//check if no more entries
		if (utp == NULL)
			break;

		if (strncmp(utp->ut_line, ptyName, UT_LINESIZE) == 0)
		{
			memset(&ut, 0, sizeof(struct utmp));
			ut.ut_type = DEAD_PROCESS;
			ut.ut_pid = pid;
			strncpy(ut.ut_line, ptyName, sizeof(ut.ut_line));
			ut.ut_tv.tv_sec = time(NULL);

			//update utmp entry with logout info
			pututline(&ut);
			break;
		}
	}

	endutent();
}

//write logout entry to wtmp file
//permanently logs logout event
void logoutWtmp(const char *ptyName, pid_t pid)
{
	struct utmp ut;

	memset(&ut, 0, sizeof(struct utmp));
	ut.ut_type = DEAD_PROCESS;
	ut.ut_pid = pid;
	strncpy(ut.ut_line, ptyName, sizeof(ut.ut_line));
	ut.ut_tv.tv_sec = time(NULL);

	//append logout entry to wtmp
	updwtmp(_PATH_WTMP, &ut);
}


//get hostname from client socket address
//performs reverse DNS lookup if possible
void getClientHostname(int sockFd, char *hostname, size_t len)
{
	struct sockaddr_in addr;
	socklen_t addrLen = sizeof(addr);
	struct hostent *he;

	//get peer address from socket
	if (getpeername(sockFd, (struct sockaddr *) &addr, &addrLen) == -1)
	{
		strncpy(hostname, "unknown", len);
		return;
	}

	//attempt reverse DNS lookup
	he = gethostbyaddr(&addr.sin_addr, sizeof(addr.sin_addr), AF_INET);
	if (he == NULL)
	{
		strncpy(hostname, he->h_name, len);
	}
	else
	{
		inet_ntop(AF_INET, &addr.sin_addr, hostname, len);
	}
}


//read username from client connection
//read username sent by client before login
int readUsername(int sockFd, char *username, size_t len)
{
	ssize_t numRead;
	char buf[USERNAME_MAX];
	size_t i = 0;

	//read username character by character
	while (i < len - 1)
	{
		numRead = read(sockFd, &buf[i], 1);
		if (numRead <= 0)
			return -1;

		if (buf[i] == '\n')
		{
			buf[i] = '\0';
			break;
		}

		i++;
	}

	buf[i] = '\0';

	strncpy(username, buf, len);

	return 0;
}

//handle individual client connection in child process
//sockFd is file descriptor for client socket
void handleClient(int sockFd)
{
	int masterFd;
	pid_t childPid;
	char buf[BUF_SIZE];
	ssize_t numRead;
	fd_set readfds;
	int maxfd;
	char slaveName[256];
	char *ptyName;
	char hostname[HOSTNAME_MAX];
	char username[USERNAME_MAX];
	int status;

	getClientHostname(sockFd, hostname, HOSTNAME_MAX);

	write(sockFd, "Username: ", 10);

	if (readUsername(sockFd, username, USERNAME_MAX) == -1)
	{
		perror("readUsername");
		close(sockFd);
		exit(EXIT_FAILURE);
	}
	
	printf("Login attempt: user=%s host=%s\n", username, hostname);

	//fork process and create PTY for login
	//slaveName receives PTY device path
	childPid = ptyFork(&masterFd, slaveName, sizeof(slaveName), NULL, NULL);
	if (childPid == -1)
	{
		perror("ptyFork");
		close(sockFd);
		exit(EXIT_FAILURE);
	}

	//check if this is grandchild process
	if (childPid == 0)
	{
		execlp("login", "login", username, (char *) NULL);
		perror("execlp login");
		exit(EXIT_FAILURE);
	}

	//parent of ptyFork continues here with relay
	ptyName = ptyDevName(slaveName);
	updateUtmp(username, ptyName, hostname, childPid);
	updateWtmp(username, ptyName, hostname, childPid);
	updateLastlog(username, ptyName, hostname);

	printf("LOgin accounting updated for %s on %s\n", username, ptyName);

	maxfd = (sockFd > masterFd) ? sockFd : masterFd;

	for (;;)
	{
		FD_ZERO(&readfds);
		FD_SET(sockFd, &readfds);
		FD_SET(masterFd, &readfds);

		if (select(maxfd + 1, &readfds, NULL, NULL, NULL) == -1)
		{
			if (errno == EINTR)
				continue;
			perror("select");
			break;
		}

		if (FD_ISSET(sockFd, &readfds))
		{
			numRead = read(sockFd, buf, BUF_SIZE);
			if (numRead <= 0)
				break;

			if (write(masterFd, buf, numRead) != numRead)
			{
				perror("write to pty");
				break;
			}
		}

		if (FD_ISSET(masterFd, &readfds))
		{
			numRead = read(masterFd, buf, BUF_SIZE);
			if (numRead <= 0)
				break;

			if (write(sockFd, buf, numRead) != numRead)
			{
				perror("write to socket");
				break;
			}
		}
	}

	printf("Logout: user=%s pty=%s\n", username, ptyName);
	
	removeUtmp(ptyName, childPid);
	logoutWtmp(ptyName, childPid);

	printf("Logout accounting updated for %s\n", username);

	//wait for login process to terminate
	waitpid(childPid, &status, 0);

	close(masterFd);
	close(sockFd);
	exit(EXIT_SUCCESS);
}

int main(void)
{
	int listenFd, connFd;
	struct sockaddr_in servAddr;
	struct sigaction sa;
	int optval = 1;

	listenFd = socket(AF_INET, SOCK_STREAM, 0);
	if (listenFd == -1)
	{
		perror("socket");
		exit(EXIT_FAILURE);
	}

	if (setsockopt(listenFd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1)
	{
		perror("setsockopt");
		exit(EXIT_FAILURE);
	}

	memset(&servAddr, 0, sizeof(servAddr));
	servAddr.sin_family = AF_INET;
	servAddr.sin_addr.s_addr = INADDR_ANY;
	servAddr.sin_port = htons(PORT);

	if (bind(listenFd, (struct sockaddr *) &servAddr, sizeof(servAddr)) == -1)
	{
		perror("bind");
		exit(EXIT_FAILURE);
	}

	if (listen(listenFd, BACKLOG) == -1)
	{
		perror("listen");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = sigchldHandler;

	if (sigaction(SIGCHLD, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	printf("Remote login server listening on port %d\n", PORT);

	//main server loop accepts client connections 
	for (;;)
	{
		connFd = accept(listenFd, NULL, NULL);
		if (connFd == -1)
		{
			if (errno == EINTR)
				continue;
			perror("accept");
			continue;
		}

		printf("New client connected\n");

		switch (fork())
		{
			case -1:
				perror("fork");
				close(connFd);
				break;

			case 0:
				close(listenFd);
				handleClient(connFd);
				break;

			default:
				close(connFd);
				break;
		}
	}
}



	










