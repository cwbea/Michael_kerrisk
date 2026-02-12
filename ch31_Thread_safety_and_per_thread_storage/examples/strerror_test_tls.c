#include <stdio.h>
#include <pthread.h>
#include <errno.h>
#include "strerror_tls.h"

void *threadFunc(void *arg)
{
	(void) arg;

	printf("Other thread about to call strerror()\n");

	char *str = strerror(EPERM);

	printf("Other thread: str (%p) = %s\n", (void *)str, str);

	return NULL;
}


int main(void)
{
	pthread_t t1;

	printf("Main thread has called strerror()\n");

	pthread_create(&t1, NULL, threadFunc, NULL);

	//main thread calls strerror() with EINVAL (invalid argument)
	char *str = strerror(EINVAL);

	printf("Main thread: str (%p) = %s\n", (void *)str, str);

	pthread_join(t1, NULL);

	return 0;
}
