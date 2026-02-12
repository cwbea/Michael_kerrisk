#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include <pthread.h>

#define MAX_PATH_LEN 1024

static pthread_key_t dirname_key;
static pthread_key_t basename_key;

static void buffer_destructor(void *ptr)
{
	free(ptr);
}

static pthread_once_t dirname_once = PTHREAD_ONCE_INIT;
static pthread_once_t basename_once = PTHREAD_ONCE_INIT;

static void dirname_key_init(void)
{
	pthread_key_create(&dirname_key, buffer_destructor);
}

static void basename_key_init(void)
{
	pthread_key_create(&basename_key, buffer_destructor);
}

char *tsd_dirname(const char *path)
{
	pthread_once(&dirname_once, dirname_key_init);

	char *buf = pthread_getspecific(dirname_key);
	if (buf == NULL)
	{
		buf = malloc(MAX_PATH_LEN);
		if (buf == NULL) return NULL;
		pthread_setspecific(dirname_key, buf);
	}

	strncpy(buf, path, MAX_PATH_LEN - 1);
	buf[MAX_PATH_LEN - 1] = '\0';

	return dirname(buf);
}

char *tsd_basename(const char *path)
{
	pthread_once(&basename_once, basename_key_init);

	char *buf = pthread_getspecific(basename_key);

	if (buf == NULL)
	{
		buf = malloc(MAX_PATH_LEN);
		if (buf == NULL) return NULL;
		pthread_setspecific(basename_key, buf);
	}

	strncpy(buf, path, MAX_PATH_LEN - 1);
	buf[MAX_PATH_LEN - 1] = '\0';

	return basename(buf);
}

void *thread_func(void *arg)
{
	const char *path = (const char *)arg;

	char *d = tsd_dirname(path);
	char *b = tsd_basename(path);

	printf("Thread %lu: dirname(%s) = %s\n", pthread_self(), path, d);
	printf("Thread %lu: basename(%s) = %s\n", pthread_self(), path, b);

	return NULL;
}


int main(void)
{
	pthread_t t1, t2;

	pthread_create(&t1, NULL, thread_func, (void *)"home/user/docs/file.txt");
	pthread_create(&t2, NULL, thread_func, (void *)"etc/passwd");

	pthread_join(t1, NULL);
	pthread_join(t2, NULL);

	return 0;
}
