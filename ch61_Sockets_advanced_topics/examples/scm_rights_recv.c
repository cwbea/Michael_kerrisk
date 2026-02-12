#include "scm_rights.h"

#define BUF_SIZE 100

int main(int argc, char *argv[])
{
	union 
	{
		char buf[CMSG_SPACE(sizeof(int))];
		struct cmsghdr align;
	} controlMsg;

	bool useDatagramSocket = false;
	bool verbose = false;
	int opt;

	while ((opt = getopt(argc, argv, "dv")) != -1)
	{
		switch (opt)
		{
			case 'd':
				useDatagramSocket = true;
				break;

			case 'v':
				verbose = true;
				break;

			default:
				usageErr("%s [options]\n",
				" Options:\n"
			       " -d  Use datagram socket (default is stream)\n"
			       " -v  Be verbose\n",
				argv[0]);
		}
	}

	if (remove(SOCK_PATH) == -1 && errno != ENOENT)
		errExit("remove-%s", SOCK_PATH);

	int sfd;

	if (useDatagramSocket)
	{
		//create and bind socket directly
		sfd = unixBind(SOCK_PATH, SOCK_DGRAM);
		if (sfd == -1)
			errExit("unixBind");
	}
	else
	{
		//create, bind, listen and accept
		int lfd = unixBind(SOCK_PATH, SOCK_STREAM);
		if (lfd == -1)
			errExit("unixBind");

		if (listen(lfd, 5) == -1)
			errExit("listen");

		sfd = accept(lfd, NULL, NULL);
		if (sfd == -1)
			errExit("accept");

		close(lfd);
	}

	struct msghdr msgh = {0};
	
	//we dont need the peer (sender's address)
	msgh.msg_name = NULL;
	msgh.msg_namelen = 0;

	struct iovec iov;
	int data;
	iov.iov_base = &data;
	iov.iov_len = sizeof(data);

	msgh.msg_iov = &iov;
	msgh.msg_iovlen = 1;
	msgh.msg_control = controlMsg.buf;
	msgh.msg_controllen = sizeof(controlMsg.buf);

	//receive the msg (data + ancilliary)
	ssize_t nr = recvmsg(sfd, &msgh, 0);
	if (nr == -1)
		errExit("recvmsg");

	if (verbose)
		printf("recvmsg() returned %zd\n", nr);

	if (nr > 0 && verbose)
		printf("Received data = %d\n", data);

	//validate the control msg
	struct cmsghdr *cmsgp = CMSG_FIRSTHDR(&msgh);
	if (cmsgp == NULL || cmsgp->cmsg_len != CMSG_LEN(sizeof(int)))
		fatal("bad cmsg header / message length");

	if (cmsgp->cmsg_level != SOL_SOCKET)
		fatal("cmsg_level != SOL_SOCKET");

	if (cmsgp->cmsg_type != SCM_RIGHTS)
		fatal("cmsg_type != SCM_RIGHTS");

	//the received fd (an int) is typically different fd number
	//than was used in the sending process
	
	int fd;

	memcpy(&fd, CMSG_DATA(cmsgp), sizeof(int));

	printf("Received FD %d\n", fd);

	//having obtained the fd, read and display file contents
	for (;;)
	{
		char buf[BUF_SIZE];
		ssize_t numRead;

		numRead = read(fd, buf, BUF_SIZE);
		if (numRead == -1)
			errExit("read");

		if (numRead == 0)
			break;

		if (write(STDOUT_FILENO, buf, numRead) != numRead)
			errExit("write");
		
	}

	close(fd);
	close(sfd);

	exit(EXIT_SUCCESS);
}





