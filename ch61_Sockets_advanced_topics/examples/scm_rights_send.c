#include "scm_rights.h"

int main(int argc, char *argv[])
{
	//union to hold the control msg (ancilliary data) buffer
	//this ensures proper memory alignment for cmsghdr structure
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
				usageErr("%s [options] file\n"
					 " options -d   Use datagram socket "
					 "(default is stream)\n", argv[0]);
		}
	}

	if (argc != optind + 1)
		usageErr("%s [-d] file\n", argv[0]);

	int fd = open(argv[optind], O_RDONLY);
	if (fd == -1)
		errExit("open");

	//msg header structure for sendmsg()
	struct msghdr msgh = {0};

	//NULL because we use connect() : it can be used to specify the address
	//of the destination socket when sending datagrams
	msgh.msg_name = NULL;

	msgh.msg_namelen = 0;

	//we must transmit at least 1 byte of real data in order to send 
	//ancilliary data
	
	//struct for scatter/gather I/O
	struct iovec iov;
	int data = 12345;

	iov.iov_base = &data;
	iov.iov_len = sizeof(data);
	
	msgh.msg_iov =  &iov;
	msgh.msg_iovlen = 1;

	//print the data being sent if verbose mode is enabled
	if (verbose)
		printf("Sending data = %d\n", data);

	//set 'msgh' fields to describe the ancilliary data buffer
	msgh.msg_control = controlMsg.buf;
	msgh.msg_controllen = sizeof(controlMsg.buf);

	//control msg buffer must be zero-initialised in order for 
	//CMSG_NXTHDR() macro to work correctly. the macro isn't used
	//in this example because there is only one block of ancilliary
	//data. we show this step to demonstrate best practice.
	memset(controlMsg.buf, 0, sizeof(controlMsg.buf));

	//set message header to describe the ancilliary data that we want to send

	//get a pointer to the first control msg header in the buffer
	//CMSG_FIRSTHDR() returns pointer to first cmsghdr in the ancilliary data
	//CMSG_FIRSTHDR looks at msgh.msg_control only
	//if controlMsg.buf = [ cmsghdr header | FD data ]
	//cmsgp → points at start of header
	//This macro casts the start of msgh.msg_control (i.e., buf) to struct cmsghdr *.
	//Now cmsgp is a typed pointer — the compiler and kernel know to interpret the first 	     //bytes of buf as a cmsghdr
	struct cmsghdr *cmsgp = CMSG_FIRSTHDR(&msgh);
	
	//CMSG_LEN() calculates size including header but without trailing padding
	//tells the kernel how big the header + data block is
	cmsgp->cmsg_len = CMSG_LEN(sizeof(int));
	
	//set the protocol level
	cmsgp->cmsg_level = SOL_SOCKET;
	
	//type of ancilliary data - SCM_RIGHTS means file descriptor
	cmsgp->cmsg_type = SCM_RIGHTS;
	
	//copy the fd into the data portion of the control
	//CMSG_DATA(cmsgp) points immediately after the header inside the buffer
	memcpy(CMSG_DATA(cmsgp), &fd, sizeof(int));

	//so now controlMsg.buf contains
	//[ cmsghdr header | actual fd (int) ]

	//connect to the peer socket
	
	int sfd = unixConnect(SOCK_PATH, useDatagramSocket ? SOCK_DGRAM : SOCK_STREAM);
	if (sfd == -1)
		errExit("unixConnect");

	printf("Sending FD %d\n", fd);

	//send real + ancilliary data.
	ssize_t ns = sendmsg(sfd, &msgh, 0);
	if (ns == -1)
		errExit("sendmsg");

	if (verbose)
		printf("sendmsg() returned %zd\n", ns);

	//close the file descriptor in this process
	//the receiver now has it's own copy
	if (close(fd) == -1)
		errExit("close");

	close(sfd);
	exit(EXIT_SUCCESS);
}


	





