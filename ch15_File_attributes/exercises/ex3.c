#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/sysmacros.h>

static void displayStatInfo(const struct stat *sb)
{
	printf("File type: ");
	switch (sb->st_mode & S_IFMT)
	{
		case S_IFREG: 		printf("regular file\n"); break;
		case S_IFDIR: 		printf("directory\n"); break;
		case S_IFCHR: 		printf("character device\n"); break;
		case S_IFBLK: 		printf("block device\n"); break;
		case S_IFLNK: 		printf("symbolic (soft) link\n"); break;
		case S_IFIFO: 		printf("FIFO or pipe\n"); break;
		case S_IFSOCK: 		printf("socket\n"); break;
		default:		printf("unknown file type?\n"); break;
	}

	printf("Device containing i-node: major=%ld minor=%ld\n", 
			(long)major(sb->st_dev), (long)minor(sb->st_dev));

	printf("I-node number: %ld\n", (long)sb->st_ino);
	
	printf("Mode: %lo (octal)\n", (unsigned long)sb->st_mode);
	
	printf("Number of (hard) links: %ld\n", (long)sb->st_nlink);
	
	printf("Ownership: UID=%ld GID=%ld\n", (long)sb->st_uid, (long)sb->st_gid);
	
	if (S_ISCHR(sb->st_mode) || S_ISBLK(sb->st_mode))
	{
		printf("Device number (st_rdev): major=%ld; minor=%ld\n",
				(long)major(sb->st_rdev), (long)minor(sb->st_rdev));
	}

	printf("File size: %lld bytes\n", (long long)sb->st_size);

	printf("Optimal I/O block size: %ld bytes\n", (long)sb->st_blksize);

	printf("512B blocks allocated: %lld\n", (long long)sb->st_blocks);

	printf("Last file access:	%s.%09ld",
			ctime(&sb->st_atime), sb->st_atim.tv_nsec);

	printf("Last file modificationL %s.%09ld", 
			ctime(&sb->st_mtime), sb->st_mtim.tv_nsec);

	printf("Last status change:	%s.%09ld", 
			ctime(&sb->st_ctime), sb->st_ctim.tv_nsec);
}


int main(int argc, char *argv[])
{
	struct stat sb;
	int statLink;
	int fname;

	statLink = (argc > 1) && strcmp(argv[1], "-l") == 0;

	fname = statLink ? 2 : 1;

	if (fname >= argc || (argc > 1 && strcmp(argv[1], "--help") == 0))
	{
		fprintf(stderr, "Usage: %s [-l] file\n", argv[0]);
		fprintf(stderr, "  -l = use lstat() instead of stat()\n");
		exit(EXIT_FAILURE);
	}

	if (statLink)
	{
		if (lstat(argv[fname], &sb) == -1)
		{
			perror("lstat");
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		if (stat(argv[fname], &sb) == -1)
		{
			perror("stat");
			exit(EXIT_FAILURE);
		}
	}

	displayStatInfo(&sb);

	exit(EXIT_SUCCESS);
}





