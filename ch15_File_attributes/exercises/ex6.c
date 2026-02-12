#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[])
{
	int i;
	struct stat sb;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s file...\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	for (i = 1; i < argc; i++)
	{
		if (stat(argv[i], &sb) == -1)
		{
			fprintf(stderr, "stat error on %s: %s\n", argv[i], strerror(errno));
			continue;
		}

		mode_t newMode = sb.st_mode;

		newMode |= S_IRUSR;
		newMode |= S_IRGRP;
		newMode |= S_IROTH;

		if (S_ISDIR(sb.st_mode) ||
				(sb.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)))
		{
			newMode |= S_IXUSR;
			newMode |= S_IXGRP;
			newMode |= S_IXOTH;
		}

		if (chmod(argv[i], newMode) == -1)
		{
			fprintf(stderr, "chmod error on %s: %s\n", argv[i], strerror(errno));
		}
	}

	exit(EXIT_SUCCESS);
}
