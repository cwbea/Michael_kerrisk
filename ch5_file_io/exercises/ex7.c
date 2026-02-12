#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/uio.h>
#include <stdint.h>

ssize_t my_writev(int fd, const struct iovec *iov, int iovcnt)
{
	if (iov ==  NULL || iovcnt < 0) 
	{
		errno = EINVAL;
		return -1;
	}

	if (iovcnt == 0)
	{
		return 0;
	}

	size_t total = 0;

	for (int i = 0; i < iovcnt; i++)
	{
		if (iov[i].iov_len > SIZE_MAX - total)
		{
			errno = EOVERFLOW;
			return -1;
		}

		total += iov[i].iov_len;
	}

	void *buf = NULL;

	if (total > 0)
	{
		buf = malloc(total);
		if (buf == NULL)
		{
			errno = ENOMEM;
			return -1;
		}
	}

	unsigned char *p = (unsigned char *)buf;

	size_t left = total;

	for (int i = 0; i < iovcnt; i++)
	{
		if (iov[i].iov_len == 0)
		{
			continue;
		}

		memcpy(p, iov[i].iov_base, iov[i].iov_len);

		p += iov[i].iov_len;

		left -= iov[i].iov_len;
	}

	size_t written = 0;

	while (written < total)
	{
		ssize_t n = write(fd, (const unsigned char *)buf + written, total - written);
		if (n < 0 && errno == EINTR)
		{
			continue;
		}


		if (n < 0)
		{
			int saved = errno;
			free(buf);
			errno = saved;
			return -1;
		}

		if (n == 0)
		{
			break;
		}

		written += (size_t)n;
	}

	free(buf);

	return (ssize_t)written;
}


ssize_t my_readv(int fd, const struct iovec *iov, int iovcnt)
{
	if (iov ==  NULL || iovcnt < 0)
	{
		errno = EINVAL;
		return -1;
	}

	if (iovcnt == 0)
	{
		return 0;
	}

	ssize_t total = 0;

	for (int i = 0; i < iovcnt; i++)
	{
		if (iov[i].iov_len > SIZE_MAX - total)
		{
			errno = EOVERFLOW;
			return -1;
		}

		total += iov[i].iov_len;
	}

	if (total == 0)
	{
		return 0;
	}

	void *buf = malloc(total);

	if (buf == NULL)
	{
		errno = ENOMEM;
		return -1;
	}

	size_t got = 0;

	while (got < total)
	{
		ssize_t n = read(fd, (unsigned char *)buf + got, total - got);

		if (n < 0 && errno == EINTR)
		{
			continue;
		}

		if (n < 0)
		{
			int saved = errno;
			free(buf);
			errno = saved;
			return -1;
		}

		if (n == 0)
		{
			break;
		}

		got += (size_t)n;
	}

	size_t copied = 0;
	size_t remain = got;
	size_t offset = 0;

	for (int i = 0; i < iovcnt && remain > 0; i++)
	{
		size_t take = iov[i].iov_len;

		if (take > remain)
		{
			take = remain;
		}

		if (take > 0)
		{
			memcpy(iov[i].iov_base, (const unsigned char *)buf + offset, take);

			offset += take;

			remain -= take;

			copied += take;
		}
	}

	free(buf);

	return (ssize_t)got;
}

int main(void)
{
	int p[2];

	if (pipe(p) == -1)
	{
		perror("pipe");
		return 1;
	}

	const char *a = "Hello, ";
	const char *b = "vector ";
	const char *c = "world!";

	struct iovec wvec[3];

	wvec[0].iov_base = (void *)a;
	wvec[0].iov_len = strlen(a);

	wvec[1].iov_base = (void *)a;
	wvec[1].iov_len = strlen(b);

	wvec[2].iov_base = (void *)c;
	wvec[2].iov_len = strlen(c);

	ssize_t sent = my_writev(p[1], wvec, 3);

	if (sent < 0)
	{
		perror("my_writev");
		close(p[0]);
		close(p[1]);
		return 1;
	}

	if (close(p[1]) == -1)
	{
		perror("close write");
		close(p[0]);
		return -1;
	}

	char r0[8];
	char r1[8];
	char r2[16];

	memset(r0, 0, sizeof(r0));
	memset(r1, 0, sizeof(r1));
	memset(r2, 0, sizeof(r2));

	struct iovec rvec[3];

	rvec[0].iov_base = r0;
	rvec[0].iov_len = sizeof(r0) - 1;

	rvec[1].iov_base = r1;
	rvec[1].iov_len = sizeof(r1) - 1;

	rvec[2].iov_base = r2;
	rvec[2].iov_len = sizeof(r2) - 1;

	ssize_t got = my_readv(p[0], rvec, 3);

	if (got < 0)
	{
		perror("my_readv");
		close(p[0]);
		return 1;
	}

	if (close(p[0]) == -1)
	{
		perror("close read");
		return 1;
	}

	printf("sent %zd bytes, got %zd bytes\n", sent, got);

	printf("Part 1: \"%s\"\n", r0);
	printf("Part 2: \"%s\n", r1);
	printf("Part 3: \"%s\"\n", r2);

	return 0;
}
	
	
		

