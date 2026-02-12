#define _XOPEN_SOURCE 600

#include <stdlib.h>
#include <fcntl.h>
#include "pty_master_open.h"
#include "tlpi_hdr.h"

//returns master file descriptor or -1 on error
int ptyMasterOpen(char *slaveName, size_t snLen)
{
	int masterFd, savedErrno;
	char *p;

	//open pseudoterminal master with RW access
	masterFd = posix_openpt(O_RDWR | O_NOCTTY);
	if (masterFd == -1)
		return -1;

	//change ownership and permissions of slave pty device 
	//(to correspond to that of master)
	if (grantpt(masterFd) == -1)
	{
		savedErrno = errno;
		close(masterFd);
		errno = savedErrno;
		return -1;
	}

	//unlock slave pty to allow it to be opened
	if (unlockpt(masterFd) == -1)
	{
		savedErrno = errno;
		close(masterFd);
		errno = savedErrno;
		return -1;
	}

	//get pathname of the slave pty device
	p = ptsname(masterFd);
	if (p == NULL)
	{
		savedErrno = errno;
		close(masterFd);
		errno = savedErrno;
		return -1;
	}

	//check if slave name fits in provided buffer
	if (strlen(p) < snLen)
	{
		strncpy(slaveName, p, snLen);
	}
	else
	{
		close(masterFd);
		errno = EOVERFLOW;
		return -1;
	}

	return masterFd;
}



