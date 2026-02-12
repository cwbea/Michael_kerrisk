#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

static int avail = 0;

static void *producer(void *arg)
{
	int cnt = atoi((char *) arg);

	for (int j = 0; j < cnt; j++)
	{
		sleep(1);

		int s = pthread_mutex_lock(&mtx);
		if (s != 0)
		{
			perror("pthread_mutex_lock");
			exit(EXIT_FAILURE);
		}

		avail++;

		s = pthread_mutex_unlock(&mtx);
		if (s != 0)
		{
			perror("pthread_mutex_unlock");
			exit(EXIT_FAILURE);
		}

		s = pthread_cond_signal(&cond);
		if (s != 0)
		{
			perror("pthread_cond_signal");
			exit(EXIT_FAILURE);
		}
	}

	return NULL;
}


int main(int argc, char *argv[])
{
	time_t t = time(NULL);
	
	int totRequired = 0;

	for (int j = 1; j < argc; j++)
	{
		totRequired += atoi(argv[j]);

		pthread_t tid;
		int s = pthread_create(&tid, NULL, producer, argv[j]);
		if (s != 0)
		{
			perror("pthread_create");
			exit(EXIT_FAILURE);
		}
	}

	int numConsumed = 0;
	bool done = false;

	//loop until units are consumed
	for (;;)
	{
		int s = pthread_mutex_lock(&mtx);
		if (s != 0)
		{
			perror("pthread_mutex_lock");
			exit(EXIT_FAILURE);
		}

		while (avail == 0)
		{
			s = pthread_cond_wait(&cond, &mtx);
			if (s != 0)
			{
				perror("pthread_cond_wait");
				exit(EXIT_FAILURE);
			}
		}

		while (avail > 0)
		{
			numConsumed++;
			avail--;

			printf("T=%ld: numConsumed=%d\n", (long)(time(NULL) - t), numConsumed);

			done = numConsumed >= totRequired;
		}

		s = pthread_mutex_unlock(&mtx);
		if (s != 0)
		{
			perror("pthread_mutex_unlock");
			exit(EXIT_FAILURE);
		}

		if (done)
			break;
	}

	return EXIT_SUCCESS;
}
