#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void *threadFunc(void *arg)
{
	printf("Hello from the thread! Argument = %ld\n", (long) arg);
	return NULL;
}

int main(void)
{
	pthread_t thr;
	pthread_attr_t attr;
	int s;

	s = pthread_attr_init(&attr);
	if (s != 0)
	{
		perror("pthread_attr_init");
		exit(EXIT_FAILURE);
	}

	s = pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
	if (s != 0)
	{
		perror("pthread_attr_setdetachstate");
		exit(EXIT_FAILURE);
	}

	s = pthread_create(&thr, &attr, threadFunc, (void *) 1);
	if (s != 0)
	{
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}

	s = pthread_attr_destroy(&attr);
	if (s != 0)
	{
		perror("pthread_attr_destroy");
		exit(EXIT_FAILURE);
	}

	printf("Message from main thread\n");

	sleep(1);

	exit(EXIT_SUCCESS);
}

