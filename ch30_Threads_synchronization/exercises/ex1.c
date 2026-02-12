#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static volatile int glob = 0;

struct threadArgs
{
	int id;
	int loops;
};


static void *threadFunc(void *arg)
{
	struct threadArgs *args = (struct threadArgs *) arg;
	int loc, j;

	for (j = 0; j < args->loops; j++)
	{
		loc = glob;
		loc++;
		glob = loc;

		printf("Thread %d: glob = %d\n", args->id, glob);
	}

	return NULL;
}


int main(int argc, char *argv[])
{
	pthread_t t1, t2;
	struct threadArgs arg1, arg2;
	int loops;
	int s;

	loops = (argc > 1) ? atoi(argv[1]) : 20;

	arg1.id = 1;
	arg1.loops = loops;

	arg2.id = 2;
	arg2.loops = loops;

	s = pthread_create(&t1, NULL, threadFunc, &arg1);
	if (s != 0)
	{
		perror("pthread_create t1");
		exit(EXIT_FAILURE);
	}

	s = pthread_create(&t2, NULL, threadFunc, &arg2);
	if (s != 0)
	{
		perror("pthread_create t2");
		exit(EXIT_FAILURE);
	}

	s = pthread_join(t1, NULL);
	if (s != 0)
	{
		perror("pthread_join t1");
		exit(EXIT_FAILURE);
	}

	s = pthread_join(t2, NULL);
	if (s != 0)
	{
		perror("pthread_join t2");
		exit(EXIT_FAILURE);
	}

	printf("Final value of glob = %d\n", glob);

	exit(EXIT_SUCCESS);
}

