#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static int glob = 0;

static pthread_mutex_t glob_mutex = PTHREAD_MUTEX_INITIALIZER;

static void *threadFunc(void *arg)
{
	int loops = *((int *) arg);
	int j;

	for (j = 0; j < loops; j++)
	{
		pthread_mutex_lock(&glob_mutex);
		glob++;
		pthread_mutex_unlock(&glob_mutex);
	}

	return NULL;
}


int main(int argc, char *argv[])
{
	pthread_t t1, t2;
	int loops;
	int s;

	loops = (argc > 2) ? atoi(argv[1]) : 10000000;

	s = pthread_create(&t1, NULL, threadFunc, &loops);
	if (s != 0)
	{
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}

	s = pthread_create(&t2, NULL, threadFunc, &loops);
	if (s != 0)
	{
		perror("pthread_create");
		exit(EXIT_FAILURE);
	}

	s = pthread_join(t1, NULL);
	if (s != 0)
	{
		perror("pthread_join");
		exit(EXIT_FAILURE);
	}

	
	s = pthread_join(t2, NULL);
	if (s != 0)
	{
		perror("pthread_join");
		exit(EXIT_FAILURE);
	}

	printf("glob = %d\n", glob);

	exit(EXIT_SUCCESS);
}

