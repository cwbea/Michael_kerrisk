#define _XOPEN_SOURCE 600

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <errno.h>

typedef int (*my_nftw_func)(const char *pathname, const struct stat *sb, int typeFlag, int level);

#define MY_FTW_F  1
#define MY_FTW_D  2
#define MY_FTW_SL 3
#define MY_FTW_NS 4

static int traverse(const char *dirpath, my_nftw_func func, int level)
{
	struct stat sb;
	struct dirent *entry;
	DIR *dir;
	char path[4096];

	if (lstat(dirpath, &sb) == -1)
	{
		func(dirpath, NULL, MY_FTW_NS, level);
		return 0;
	}

	int typeflag;
	if (S_ISREG(sb.st_mode)) 
		typeflag = MY_FTW_F;
	
	else if (S_ISDIR(sb.st_mode))
		typeflag = MY_FTW_D;

	else if (S_ISLNK(sb.st_mode))
		typeflag = MY_FTW_SL;

	else 
		typeflag = MY_FTW_NS;

	if (func(dirpath, &sb, typeflag, level) != 0)
		return -1;

	if (typeflag != MY_FTW_D)
		return 0;

	dir = opendir(dirpath);
	if (dir == NULL)
	{
		perror("opendir");
		return -1;
	}

	while ((entry = readdir(dir)) != NULL)
	{
		if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
			continue;

		snprintf(path, sizeof(path), "%s/%s", dirpath, entry->d_name);

		if (traverse(path, func, level + 1) == -1)
		{
			closedir(dir);
			return -1;
		}
	}

	if (closedir(dir) == -1)
	{
		perror("closedir");
		return -1;
	}

	return 0;
}


int my_nftw(const char *dirpath, my_nftw_func func)
{
	return traverse(dirpath, func, 0);
}

static int printInfo(const char *pathname, const struct stat *sb, int typeflag, int level)
{
	for (int i = 0; i < level; i++)
	{
		printf("	");
	}

	switch (typeflag)
	{
		case MY_FTW_F:
			printf("File:  ");
			break;

		case MY_FTW_D:
			printf("Dir:  ");
			break;

		case MY_FTW_SL:
			printf("Link: ");
			break;

		case MY_FTW_NS:
			printf("Unkn:  ");
			break;
	}

	printf("%s\n", pathname);
	return 0;
}


int main(int argc, char *argv[])
{
	const char *startDir = (argc > 1) ? argv[1] : ".";

	if (my_nftw(startDir, printInfo) == -1)
	{
		fprintf(stderr, "Traversal failed\n");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}
			






