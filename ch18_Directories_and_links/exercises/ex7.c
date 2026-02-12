#define _XOPEN_SOURCE 600

#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

static int regCount = 0;
static int dirCount = 0;
static int symCount = 0;
static int charCount = 0;
static int blockCount = 0;
static int fifoCount = 0;
static int sockCount = 0;
static int otherCount = 0;

static int countFiles(const char *pathname, const struct stat *sb, int typeFlag, struct FTW *ftwb)
{
	switch (sb->st_mode & S_IFMT)
	{
		case S_IFREG:
			regCount++;
			break;

		case S_IFDIR:
			dirCount++;
			break;

		case S_IFLNK:
			symCount++;
			break;

		case S_IFBLK:
			blockCount++;
			break;

		case S_IFIFO:
			fifoCount++;
			break;

		case S_IFSOCK:
			sockCount++;
			break;

		default:
			otherCount++;
			break;
	}

	return 0;
}

int main(int argc, char *argv[])
{
	if (argc > 2)
	{
		fprintf(stderr, "Usage: %s [directory]\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	const char * startDir = (argc == 2) ? argv[1] : ".";

	if (nftw(startDir, countFiles, 10, FTW_PHYS) == -1)
	{
		perror("nftw");
		exit(EXIT_FAILURE);
	}

	int total = regCount + dirCount + symCount + charCount + blockCount + fifoCount + sockCount
		+ otherCount;

	printf("\nFile type summary for directory tree starting at: %s\n", startDir);
	printf("Regular files : %d (%.2f%%)\n", regCount, (total ? (regCount * 100.0 / total) : 0));
	printf("Directories   : %d (%.2f%%)\n", dirCount, (total ? (dirCount * 100.0 / total) : 0));
	printf("Symbolic links: %d (%.2f%%)\n", symCount, (total ? (symCount * 100.0 / total) : 0));
	printf("Char devices  : %d (%.2f%%)\n", charCount,(total ? (charCount * 100.0 / total) : 0));
	printf("Block devices : %d (%.2f%%)\n", blockCount,(total ? (blockCount*100.0 / total) : 0));	     printf("FIFOs	   : %d (%.2f%%)\n", fifoCount, (total ? (fifoCount * 100.0/total) : 0));
	printf("Sockets	      : %d (%.2f%%)\n", sockCount, (total ? (sockCount * 100.0/total) : 0));
	printf("- - - - - - - - - - - - -- - - - - -- - - - - - - -- - -\n");
	printf("Total entries: %d\n", total);

	exit(EXIT_SUCCESS);

}

