#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <errno.h>
#include "strerror_tsd.h"

#define MAX_ERROR_LEN 256

static pthread_once_t once = PTHREAD_ONCE_INIT;

static pthread_key_t strerrorKey;

static void destructor(void *buf)
{
	free(buf);
}

static void createKey(void)
{
	int s;

	s = pthread_key_create(&strerrorKey, destructor);
	if (s != 0)
	{
		perror("pthread_key_create");
		exit(EXIT_FAILURE);
	}
}


char *tsd_strerror(int err)
{
	int s;
	char *buf;

	s = pthread_once(&once, createKey);
	if (s != 0)
	{
		perror("pthread_once");
		exit(EXIT_FAILURE);
	}

	buf = pthread_getspecific(strerrorKey);
	if (buf == NULL)
	{
		buf = malloc(MAX_ERROR_LEN);
		if (buf == NULL)
		{
			perror("malloc");
			exit(EXIT_FAILURE);
		}

		s = pthread_setspecific(strerrorKey, buf);
		if (s != 0)
		{
			perror("pthread_setspecific");
			exit(EXIT_FAILURE);
		}
	}

	if (strerror_r(err, buf, MAX_ERROR_LEN) != 0)
	{
		snprintf(buf, MAX_ERROR_LEN, "Unknown error %d", err);
	}

	return buf;
}
