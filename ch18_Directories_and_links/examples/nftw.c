#define _XOPEN_SOURCE 600
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ftw.h>
#include <sys/stat.h>

static void usageError(const char *programName, const char *msg)
{
	if (msg != NULL)
	{
		fprintf(stderr, "%s\n", msg);
	}

	fprintf(stderr, "Usage: %s [-d] [-m] [-p] [directory-path]\n", programName);
	fprintf(stderr, "\t-d Use FTW_DEPTH flag (process contents before directory\n");
	fprintf(stderr, "\t-m Use FTW_MOUNT flag (do not cross mount points)\n");
	fprintf(stderr, "\t-p Use FTW_PHYS flag (do not follow symbolic links)\n");

	exit(EXIT_FAILURE);
}


static int dirTree(const char *filePath, const struct stat *fileInfo, int fileType,
		struct FTW *ftwInfo)
{
	switch (fileInfo->st_mode & S_IFMT)
	{
		case S_IFREG:	printf("-"); break;
		case S_IFDIR:	printf("d"); break;
		case S_IFCHR:	printf("c"); break;
		case S_IFBLK:	printf("b"); break;
		case S_IFLNK: 	printf("l"); break;
		case S_IFIFO:	printf("p"); break;
		case S_IFSOCK:	printf("s"); break;
		default:	printf("?"); break;
	}

	printf(" %s ",
			(fileType == FTW_D)	? "D " :
			(fileType == FTW_DNR)   ? "DNR" :
			(fileType == FTW_DP)    ? "DP " :
			(fileType == FTW_F)	? "F " :
			(fileType == FTW_SL)	? "SL " :
			(fileType == FTW_SLN)	? "SLN" :
			(fileType == FTW_NS)	? "NS " : " ");

	if (fileType != FTW_NS)
		printf("%7ld ", (long) fileInfo->st_ino);
	else
		printf("     ");


	printf("%*s", 4 * ftwInfo->level, "");

	printf("%s\n", &filePath[ftwInfo->base]);

	return 0;
}


int main(int argc, char *argv[])
{
	int nftwFlags = 0;
	int option;

	while ((option = getopt(argc, argv, "dmp")) != -1)
	{
		switch (option)
		{
			case 'd': nftwFlags |= FTW_DEPTH; break;
			case 'm': nftwFlags |= FTW_MOUNT; break;
			case 'p': nftwFlags |= FTW_PHYS; break;
			default:  usageError(argv[0], NULL);
		}
	}

	if (argc > optind + 1)
		usageError(argv[0], NULL);

	if (nftw((argc > optind) ? argv[optind] : ".", dirTree, 10, nftwFlags) == -1)
	{
		perror("nftw");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}
