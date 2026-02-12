#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/stat.h>
#include <errno.h>

struct FileInfo
{
	int number;
	char name[64];
};

int compare_files(const void *a, const void *b)
{
	struct FileInfo *fa = (struct FileInfo *)a;
	struct FileInfo *fb = (struct FileInfo *)b;
	return (fa->number - fb->number);
}

double now()
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec + ts.tv_nsec / 1e9;
}


int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <num_files> <directory>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	int NF = atoi(argv[1]);
	char *dir = argv[2];

	struct FileInfo *files = malloc(NF * sizeof(struct FileInfo));
	if (!files)
	{
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	srand(time(NULL));

	for (int i = 0; i < NF; i++)
	{
		files[i].number = rand() % 1000000;
		snprintf(files[i].name, sizeof(files[i].name), "%s/x%06d", dir, files[i].number);
	}

	double start_create = now();
	for (int i = 0; i < NF; i++)
	{
		int fd = open(files[i].name, O_WRONLY | O_CREAT | O_EXCL, 0644);
		if (fd == -1)
		{
			perror("open");
			continue;
		}

		if (write(fd, "A", 1) != 1)
		{
			perror("write");
		}
		close(fd);
	}

	double end_create = now();

	qsort(files, NF, sizeof(struct FileInfo), compare_files);

	double start_delete = now();
	for (int i = 0; i < NF; i++)
	{
		if (unlink(files[i].name) == -1)
		{
			perror("unlink");
		}
	}
	double end_delete = now();

	printf("Files created: %d\n", NF);
	printf("Creation time: %.3f seconds\n", end_create - start_create);
	printf("Deletion time: %.3f seconds\n", end_delete - start_delete);
	printf("Total time   : %.3f seconds\n", (end_delete - start_create));

	free(files);
	return 0;
}


