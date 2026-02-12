#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <dirent.h>
#include <string.h>

pthread_mutex_t dir_mutex = PTHREAD_MUTEX_INITIALIZER;

void *list_files(void *arg)
{
	char *dirpath = (char *)arg;
	DIR *dirp;
	struct dirent *dp;

	dirp = opendir(dirpath);
	if (dirp == NULL)
	{
		perror("opendir");
		pthread_exit(NULL);
	}

	printf("Thread listing directory: %s\n", dirpath);

	pthread_mutex_lock(&dir_mutex);

	while ((dp = readdir(dirp)) != NULL)
	{
		if (strcmp(dp->d_name, ".") == 0 || strcmp(dp->d_name, "..") == 0)
			continue;

		printf("[%s] %s\n", dirpath, dp->d_name);
		fflush(stdout);
	}

	pthread_mutex_unlock(&dir_mutex);

	closedir(dirp);

	pthread_exit(NULL);
}


int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s dir1 [dir2 ...]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int i;

	pthread_t threads[argc - 1];

	for (i = 1; i < argc; i++)
	{
		if (pthread_create(&threads[i - 1], NULL, list_files, argv[i]) != 0)
		{
			perror("pthread_create");
			exit(EXIT_FAILURE);
		}
	}

	for (i =  1; i < argc; i++)
	{
		pthread_join(threads[i - 1], NULL);
	}

	return 0;
}
