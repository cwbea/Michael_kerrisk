#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	struct stat sb;

	if (stat(argv[1], &sb) == -1)
	{
		perror("stat before utimensat");
		exit(EXIT_FAILURE);
	}

	printf("Before utimensat():\n");
	printf("Access time:		%s", ctime(&sb.st_atime));
	printf("Modification time:	%s", ctime(&sb.st_mtime));
	printf("Status change:		%s\n", ctime(&sb.st_ctime));


	struct timespec ts[2];

	ts[0].tv_sec = 0;
	ts[0].tv_nsec = UTIME_NOW;

	ts[1].tv_sec = 0;
	ts[1].tv_nsec = UTIME_NOW;

	if (utimensat(AT_FDCWD, argv[1], ts, 0) == -1)
	{
		perror("utimensat");
		exit(EXIT_FAILURE);
	}

	if (stat(argv[1], &sb) == -1)
	{
		perror("stat after utimensat");
		exit(EXIT_FAILURE);
	}

	printf("After utimensat():\n");
	printf("Access time:		%s", ctime(&sb.st_atime));
	printf("Modification time:	%s", ctime(&sb.st_mtime));
	printf("Status change:		%s\n", ctime(&sb.st_ctime));

	printf("Timestamps of '%s' updated to current time.\n", argv[1]);

	return EXIT_SUCCESS;
}

