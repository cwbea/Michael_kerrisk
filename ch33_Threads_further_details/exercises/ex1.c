#include <stdio.h>
#include <pthread.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

pthread_barrier_t barrier;

void print_pending_signals(const char *msg)
{
	sigset_t pending;

	if (sigpending(&pending) == -1)
	{
		perror("sigpending failed");
		return;
	}

	printf("%s: Pending signals: ", msg);

	for (int sig = 1; sig < NSIG; sig++)
	{
		if (sigismember(&pending, sig))
		{
			printf("%d ", sig);
		}
	}

	printf("\n");
}

void *thread_func(void *arg)
{
	int sig = *((int *)arg);

	sigset_t block_set;

	sigemptyset(&block_set);

	sigaddset(&block_set, sig);

	if (pthread_sigmask(SIG_BLOCK, &block_set, NULL) != 0)
	{
		perror("pthread_sigmask failed");
		return NULL;
	}

	pthread_barrier_wait(&barrier);

	pthread_barrier_wait(&barrier);

	char label[50];
	
	sprintf(label, "Thread blocking signal %d", sig);

	print_pending_signals(label);

	return NULL;
}


int main()
{
	pthread_t t1, t2;

	int sig1 = SIGUSR1;
	int sig2 = SIGUSR2;

	if (pthread_barrier_init(&barrier, NULL, 3) != 0)
	{
		perror("pthread_barrier_init failed");
		return 1;
	}

	if (pthread_create(&t1, NULL, thread_func, &sig1) != 0)
	{
		perror("pthread_create t1 failed");
		return 1;
	}


	if (pthread_create(&t2, NULL, thread_func, &sig2) != 0)
	{
		perror("pthread_create t2 failed");
		return 1;
	}

	pthread_barrier_wait(&barrier);

	if (pthread_kill(t1, SIGUSR1) != 0)
	{
		perror("pthread_kill t1 failed");
	}

	if (pthread_kill(t2, SIGUSR2) != 0)
	{
		perror("pthread_kill t2 failed");
	}

	pthread_barrier_wait(&barrier);

	if (pthread_join(t1, NULL) != 0)
	{
		perror("pthread_join t1 failed");
		return 1;
	}
	
	if (pthread_join(t2, NULL) != 0)
	{
		perror("pthread_join t2 failed");
		return 1;
	}

	print_pending_signals("Main thread");

	pthread_barrier_destroy(&barrier);

	return 0;
}
