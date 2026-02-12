#define _XOPEN_SOURCE 600
#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

static void usageError(const char *progName, const char *msg)
{
	if (msg != NULL)
		fprintf(stderr, "%s\n", msg);

	fprintf(stderr, "Usage: %s [directory-path]\n", progName);
	fprintf(stderr, "This version always uses FTW_DEPTH flag.\n");
	exit(EXIT_FAILURE);
}

static int dirTree(const char *pathname, const struct stat *sbuf, int type, struct FTW *ftwb)
{
	switch (sbuf->st_mode & S_IFMT)
	{
		case S_IFREG: 	printf("-"); break;
		case S_IFDIR: 	printf("d"); break;
		case S_IFCHR:	printf("c"); break;
		case S_IFBLK:	printf("b"); break;
		case S_IFLNK:	printf("l"); break;
		case S_IFIFO:	printf("p"); break;
		case S_IFSOCK:	printf("s"); break;
		default:	printf("?"); break;
	}

	printf(" %s ",
			(type == FTW_D) ? "D "	:
			(type == FTW_DNR)? "DNR" :
			(type == FTW_F) ? "F " :
			(type == FTW_SL) ? "SL " :
			(type == FTW_SLN) ? "SLN" :
			(type == FTW_NS) ? "NS " : " ");

	if (type != FTW_NS)
		printf("%7ld ", (long)sbuf->st_ino);
	else
		printf("\n");

	printf("%*s", 4 * ftwb->level, "");
	printf("%s\n", &pathname[ftwb->base]);

	return 0;
}


int main(int argc, char *argv[])
{
	int flags = FTW_DEPTH;

	if (argc > 2)
		usageError(argv[0], NULL);

	if (nftw((argc == 2) ? argv[1] : ".", dirTree, 10, flags) == -1)
	{
		perror("nftw");
		exit(EXIT_FAILURE);
	}

	exit(EXIT_SUCCESS);
}
