#include <unistd.h>
#include <errno.h>
#include "rdwrn.h"

//function to read exactly n bytes from file descriptor fd into buffer
ssize_t readn(int fd, void *buffer, size_t n)
{
	ssize_t numRead;
	size_t totRead;
	char *buf;

	buf = buffer;

	for (totRead = 0; totRead < n; )
	{
		numRead = read(fd, buf, n - totRead);

		if (numRead == 0)
			return totRead;

		if (numRead == -1)
		{
			if (errno == EINTR)
				continue;
			else
				return -1;
		}

		totRead += numRead;

		//advance buffer pointer past the bytes we just read
		buf += numRead;
	}

	return totRead;
}


//function to write exactly n bytes from buffer to file descriptor fd
ssize_t writen(int fd, const void *buffer, size_t n)
{
	ssize_t numwritten;
	size_t totWritten;
	const char *buf;

	buf = buffer;

	for (totWritten = 0; totWritten < n; )
	{
		numWritten = write(fd, buf, n - totWritten);

		if (numWritten <= 0)
		{
			if (numWritten == -1 && errno == EINTR)
				continue;
			else
				return -1;
		}

		totWritten += numWritten;
		buf += numWritten;
	}

	return totWritten;
}


