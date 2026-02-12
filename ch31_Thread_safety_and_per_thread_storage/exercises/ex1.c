#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

typedef struct
{
	bool initialized;
	pthread_mutex_t mutex;
} one_time_t;

void one_time_init(one_time_t *control, void (*init)(void))
{
	pthread_mutex_lock(&control->mutex);

	if (!control->initialized)
	{
		init();

		control->initialized = true;
	}

	pthread_mutex_unlock(&control->mutex);
}

//example init function
void my_init(void)
{
	printf("Initialization function called\n");
}


//example usage with threads
void *thread_func(void *arg)
{
	one_time_t *control = (one_time_t *)arg;
	one_time_init(control, my_init);
	return NULL;
}

int main(void)
{
	static one_time_t control = {.initialized = false,
	       	.mutex = PTHREAD_MUTEX_INITIALIZER };

	pthread_t t1, t2;

	pthread_create(&t1, NULL, thread_func, &control);
	pthread_create(&t2, NULL, thread_func, &control);

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);

	return 0;
}


