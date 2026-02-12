#define _GNU_SOURCE

#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>

#define MAX_ERROR_LEN 256

static __thread char buf[MAX_ERROR_LEN];

char *strerror(int err)
{
	if (strerror_r(err, buf, MAX_ERROR_LEN) != 0)
	{
		snprintf(buf, MAX_ERROR_LEN, "Unknown error %d", err);
	}
	
	return buf;
}
