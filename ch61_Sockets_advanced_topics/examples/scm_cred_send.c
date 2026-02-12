#include "scm_cred.h"

int main(int argc, char *argv[])
{
	union
	{
		char buf[CMSG_SPACE(sizeof(struct ucred))];
		struct cmsghdr align;
	} controlMsg;

	bool useDatagramSocket = false;
	//if true, don't construct credential structure, the kernel automatically
	//sends our real credentials instead
	bool noExplicitCreds = false;
	int opt;
	bool verbose = false;

	while ((opt = getopt(argc, argv, "dnv")) != -1)
	{
		switch (opt)
		{
			case 'd':
				useDatagramSocket = true;
				break;

			case 'n':
				noExplicitCreds = true;
				break;

			case 'v':
				verbose = true;
				break;

			default:
				usageErr("%s [options] [PID [UID [GID]]]\n Options:\n"
				" -d	Use datagram socket (default is stream)\n"
				" -n	Don't construct explicit credentials structure\n"
				" -v	Be verbose\n"
				" Each of the arguments can be '-', meaning send process's"
				" own PID/UID/GID\n", argv[0]);
		}
	}

	struct msghdr msgh = {0};
	msgh.msg_name = NULL;
	msgh.msg_namelen = 0;
	int data = 12345;

	if (verbose)
		fprintf(stderr, "Sending data = %d\n", data);

	struct iovec iov;
	iov.iov_base = &data;
	iov.iov_len = sizeof(data);

	msgh.msg_iov = &iov;
	msgh.msg_iovlen = 1;

	if (noExplicitCreds)
	{
		//when msg_control is NULL, the kernel automatically fills in our 
		//real credentials (our actual PID, UID, GID) if the receiver has 
		//SO_PASSCRED enabled. A simpler approach
		msgh.msg_control = NULL;
		msgh.msg_controllen = 0;

		printf("Not explicitly sending a credentials structure\n");
	}
	else
	{
		//contruct an explicit credentials structure
		//although the kernel will validate them - you can't fake credentials
		//you don't have permission to use
		msgh.msg_control = controlMsg.buf;
		msgh.msg_controllen = sizeof(controlMsg.buf);

		//zero initialize control message buffer for CMSG_NXTHDR() to work
		//correctly, though not used here, it's in line with best practices
		memset(controlMsg.buf, 0, sizeof(controlMsg.buf));

		//setup the control message header (cmsghdr)
		//CMSG_FIRSTHDR() returns a pointer to the first cmsghdr in buffer
		struct cmsghdr *cmsgp = CMSG_FIRSTHDR(&msgh);

		cmsgp->cmsg_len = CMSG_LEN(sizeof(struct ucred));
		cmsgp->cmsg_level = SOL_SOCKET;
		cmsgp->cmsg_type = SCM_CREDENTIALS;

		//fill in the credential structures with values
		struct ucred creds;

		creds.pid = getpid();

		if(argc > optind && strcmp(argv[optind], "-") != 0)
			creds.pid = atoi(argv[optind]);

		creds.uid = getuid();

		if (argc > optind + 1 && strcmp(argv[optind + 1], "-") != 0)
			creds.uid = atoi(argv[optind + 1]);

		creds.gid = getgid();

		if (argc > optind + 2 && strcmp(argv[optind + 2], "-") != 0)
			creds.gid = atoi(argv[optind + 2]);

		printf("Send credentials pid=%ld, uid=%ld, gid=%ld\n",
			(long) creds.pid, (long) creds.uid, (long) creds.gid);

		memcpy(CMSG_DATA(cmsgp), &creds, sizeof(struct ucred));
	}

	int sfd = unixConnect(SOCK_PATH, useDatagramSocket ? SOCK_DGRAM : SOCK_STREAM);
	if (sfd == -1)
		errExit("unixConnect");

	//send both regular and ancilliary data using sendmsg()
	ssize_t ns = sendmsg(sfd, &msgh, 0);
	if (ns == -1)
		errExit("sendmsg");

	//if verbose mode, print how many bytes were sent (regular data only)
	if (verbose)
		printf("sendmsg() returned %zd bytes\n", ns);

	close(sfd);

	exit(EXIT_SUCCESS);
}



		



