#include "scm_cred.h"

int main(int argc, char *argv[])
{
	union
	{
		char buf[CMSG_SPACE(sizeof(struct ucred))];
		struct cmsghdr align;
	} controlMsg;

	bool useDatagramSocket = false;
	int opt;
	bool verbose = false;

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
				usageErr("%s [options]\n Options:\n"
				" -d	Use datagram socket (default is stream)\n"
				" -v	Be verbose\n", argv[0]);
		}
	}

	if (remove(SOCK_PATH) == -1 && errno != ENOENT)
		errExit("remove-%s", SOCK_PATH);

	int sfd;

	if (useDatagramSocket)
	{
		sfd = unixBind(SOCK_PATH, SOCK_DGRAM);
		if (sfd == -1)
			errExit("unixBind");
	}
	else
	{
		int lfd;
		lfd = unixBind(SOCK_PATH, SOCK_STREAM);
		if (lfd == -1)
			errExit("unixBind");

		if (listen(lfd, 5) == -1)
			errExit("listen");

		sfd = accept(lfd, NULL, NULL);
		if (sfd == -1)
			errExit("accept");

		close(lfd);
	}

	int optval = 1;

	if (setsockopt(sfd, SOL_SOCKET, SO_PASSCRED, &optval, sizeof(optval)) == -1)
		errExit("setsockopt");

	//prepare message structure used with recvmsg() to receive both
	//regular data + ancilliary data (metadata like credentials)
	struct msghdr msgh = {0};

	//msg_name field can point to a buffer where kernel will place address of the
	//sender (peer socket address) e.g in datagram sockets, it tells us who sent 
	//the message, however here we already accpeted a connection so we know who
	//the peer is (i.e for stream sockets)
	msgh.msg_name = NULL;
	msgh.msg_namelen = 0;

	//struct for regular data
	struct iovec iov;

	int data;
	
	iov.iov_base = &data;
	iov.iov_len = sizeof(data);

	msgh.msg_iov = &iov;
	msgh.msg_iovlen = 1;
	msgh.msg_control = controlMsg.buf;
	msgh.msg_controllen = sizeof(controlMsg.buf);

	//recvmsg() receives both regular data and ancilliary data
	//returns number of bytes received (regular data only, not ancilliary data)
	ssize_t nr = recvmsg(sfd, &msgh, 0);
	if (nr == -1)
		errExit("recvmsg");

	if (verbose)
	{
		printf("recvmsg() returned %zd bytes\n", nr);

		//check if we actually received data (not just ancilliary data)
		if (nr > 0)
			printf("Received data = %d\n", data);
	}

	//at this point: data contains the integer sent by sender
	//controlMsg.buf contains the ancilliary data
	
	//extract the credentials: CMSG_FIRSTHDR() is a macro that examines the 
	//msghdr structure and returns a pointer to the first cmsghdr in the 
	//ancilliary data buffer
	struct cmsghdr *cmsgp = CMSG_FIRSTHDR(&msgh);

	//perform validation checks on the control message header (cmsghdr)
	if (cmsgp == NULL || cmsgp->cmsg_len != CMSG_LEN(sizeof(struct ucred)))
		fatal("bad cmsg header / message length");

	if (cmsgp->cmsg_level != SOL_SOCKET)
		fatal("cmsg_level != SOL_SOCKET");

	if (cmsgp->cmsg_type != SCM_CREDENTIALS)
		fatal("cmsg_type != SCM_CREDENTIALS");

	//declare structures to hold credential information
	struct ucred rcred;	//hold credentials received via control message
	struct ucred scred;	//hold credentials from SO_PEERCRED

	//extract the credential data from the control message
	//CMSG_DATA() is a macro that returns a pointer to the data portion of the 
	//cmsghdr. The data portion contains a struct ucred with the credentials	
	memcpy(&rcred, CMSG_DATA(cmsgp), sizeof(struct ucred));

	printf("Received credentials pid=%ld, uid=%ld, gid=%ld\n", 
		       	(long)rcred.pid, (long)rcred.uid, (long)rcred.gid);

	/*ALTERNATIVE METHOD - GET CREDENTIALS VIA SO_PEERCRED
	This is a read-only socket option that returns the credentials of the
        connected peer without requiring them to send ancillary data.

       Key differences from SCM_CREDENTIALS:
       - SO_PEERCRED: Retrieved via getsockopt(), automatic, no explicit sending needed
       - SCM_CREDENTIALS: Sent/received via sendmsg/recvmsg, can be customized

       SO_PEERCRED works on:
       - Unix domain stream sockets (after connection is established)
       - Unix domain sockets created with socketpair()
       - Unix domain datagram sockets (if explicitly connected) */

	socklen_t len = sizeof(struct ucred);

	if (getsockopt(sfd, SOL_SOCKET, SO_PEERCRED, &scred, &len) == -1)
		errExit("getsockopt");

	/* If verbose mode is enabled, print the credentials we got from SO_PEERCRED.
       Note: These credentials represent the peer at the time of connection.
       They might differ slightly from rcred if the sender explicitly modified
       the credentials they sent via SCM_CREDENTIALS */

        if (verbose)
		printf("Credentials from SO_PEERCRED: pid=%ld, euid=%ld, egid=%ld\n",
			(long) scred.pid, (long) scred.uid, (long) scred.gid);

	close(sfd);

	exit(EXIT_SUCCESS);
}





































