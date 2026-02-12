//Error check wasn't applied either due to kernel mutex optimization 
//or NPTL silently mapped ERRORCHECK to recursive.

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	pthread_mutex_t mtx;
	pthread_mutexattr_t mtxAttr;
	int s;
	int type;

	s = pthread_mutexattr_init(&mtxAttr);
	if (s != 0)
	{
		perror("pthread_mutexattr_init");
		exit(EXIT_FAILURE);
	}

	s = pthread_mutexattr_settype(&mtxAttr, PTHREAD_MUTEX_ERRORCHECK);
	if (s != 0)
	{
		perror("pthread_mutexattr_settype");
		exit(EXIT_FAILURE);
	}

	s = pthread_mutexattr_gettype(&mtxAttr, &type);
	if (s != 0)
	{
		perror("pthread_mutexattr_gettype");
		exit(EXIT_FAILURE);
	}

	printf("After settype mutex type = %d\n", type);

	s = pthread_mutex_init(&mtx, &mtxAttr);
	if (s != 0)
	{
		perror("pthread_mutex_init");
		exit(EXIT_FAILURE);
	}

	s = pthread_mutexattr_gettype(&mtxAttr, &type);
	if (s != 0)
	{
		perror("pthread_mutexattr_gettype");
		exit(EXIT_FAILURE);
	}

	printf("After init() Mutex type = %d\n", type);

	s = pthread_mutexattr_destroy(&mtxAttr);
	if (s != 0)
	{
		perror("pthread_mutexattr_destroy");
		exit(EXIT_FAILURE);
	}

	//try locking the mutex twice to show ERRORCHECK in action
	s = pthread_mutex_lock(&mtx);
	if (s != 0)
	{
		perror("pthread_mutex_lock (first)");
	}
	else
	{
		printf("First lock succeeded\n");
	}

	//locking mutex again from the same thread
	s = pthread_mutex_lock(&mtx);
	if (s != 0)
	{
		perror("pthread_mutex_lock (second)");
	}
	else
	{
		printf("second lock succeeded (unexpected)\n");
	}

	//unlock mutex once
	s = pthread_mutex_unlock(&mtx);
	if (s != 0)
	{
		perror("pthread_mutex_unlock");
		exit(EXIT_FAILURE);
	}

	s = pthread_mutex_destroy(&mtx);
	if (s != 0)
	{
		perror("pthread_mutex_destroy");
		exit(EXIT_FAILURE);
	}

	printf("Program completed successfully\n");
	exit(EXIT_SUCCESS);
}
	


