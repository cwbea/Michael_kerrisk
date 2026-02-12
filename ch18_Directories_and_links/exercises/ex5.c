#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <fcntl.h>

char *my_getcwd(char *buf, size_t size)
{
	int orig_fd = open(".", O_RDONLY);
	if (orig_fd == -1)
	{
		perror("open");
		return NULL;
	}

	char *path = malloc(size);
	if (path == NULL)
	{
		perror("malloc");
		close(orig_fd);
		return NULL;
	}

	path[0] = '\0';

	struct stat cur_stat, parent_stat;

	while (1)
	{
		if (stat(".", &cur_stat) == -1)
		{
			perror("stat");
			free(path);
			fchdir(orig_fd);
			close(orig_fd);
			return NULL;
		}

		if (chdir("..") == -1)
		{
			perror("chdir");
			free(path);
			fchdir(orig_fd);
			close(orig_fd);
			return NULL;
		}

		if (stat(".", &parent_stat) == -1)
		{
			perror("stat");
			free(path);
			fchdir(orig_fd);
			close(orig_fd);
			return NULL;
		}

		if (cur_stat.st_ino == parent_stat.st_ino &&
				cur_stat.st_dev == parent_stat.st_dev)
		{
			if (strlen(path) == 0)
			{
				strcpy(path, "/");
			}

			break;
		}

		DIR *dp = opendir(".");
		if (dp == NULL)
		{
			perror("opendir");
			free(path);
			fchdir(orig_fd);
			close(orig_fd);
			return NULL;
		}

		struct dirent *d;
		char *entry_name = NULL;

		while ((d = readdir(dp)) != NULL)
		{
			struct stat entry_stat;
			if (stat(d->d_name, &entry_stat) == -1)
				continue;

			if (entry_stat.st_ino == cur_stat.st_ino &&
					entry_stat.st_dev == cur_stat.st_dev)
			{
				entry_name = strdup(d->d_name);
				break;
			}
		}

		closedir(dp);

		if (entry_name == NULL)
		{
			fprintf(stderr, "Failed to find directory name\n");
			free(path);
			fchdir(orig_fd);
			close(orig_fd);
			return NULL;
		}

		char *new_path = malloc(size);
		if (new_path ==  NULL)
		{
			perror("malloc");
			free(entry_name);
			free(path);
			fchdir(orig_fd);
			close(orig_fd);
			return NULL;
		}

		snprintf(new_path, size, "/%s%s", entry_name, path);

		free(entry_name);
		free(path);

		path = new_path;
	}

	
	if (strlen(path) + 1 > size)
	{
		fprintf(stderr, "Buffer too small\n");
		free(path);
		fchdir(orig_fd);
		close(orig_fd);
		return NULL;
	}

	strcpy(buf, path);
	free(path);

	fchdir(orig_fd);
	close(orig_fd);

	return buf;
}


int main()
{
	char buf[PATH_MAX];

	if (my_getcwd(buf, sizeof(buf)) == NULL)
	{
		fprintf(stderr, "my_getcwd failed\n");
		exit(EXIT_FAILURE);
	}

	printf("Current directory is: %s\n", buf);
	return 0;
}
	
						




		

		

