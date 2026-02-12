#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <errno.h>

static void *threadFunc(void *arg)
{
	(void) arg;

	char *str;
	
	printf("Other thread about to call strerror()\n");

	str = strerror(EPERM);

	printf("Other thread: str (%p) = %s\n", str, str);

	return NULL;
}

int main(void)
{
	pthread_t t;
	int s;
	char *str;

	str = strerror(EINVAL);

	printf("Main thread has called strerror()\n");

	s = pthread_create(&t, NULL, threadFunc, NULL);

	if (s != 0)
	{
		fprintf(stderr, "pthread_create failed: %s\n", strerror(s));
		exit(EXIT_FAILURE);
	}

	s = pthread_join(t, NULL);
	
	if (s != 0)
	{
		fprintf(stderr, "pthread_join failed: %s\n", strerror(s));
		exit(EXIT_FAILURE);
	}

	printf("Main thread: str (%p) = %s\n", str, str);

	exit(EXIT_SUCCESS);
}

