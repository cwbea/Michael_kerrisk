#include <stdio.h>
#include <sys/statvfs.h>
#include <sys/vfs.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	struct statvfs svfs;
	struct statfs sfs;

	if (argc < 2)
	{
		printf("Usage: %s <path>\n", argv[0]);
		exit(1);
	}

	if (statvfs(argv[1], &svfs) != 0)
	{
		perror("statvfs failed");
		exit(1);
	}

	if (statfs(argv[1], &sfs) != 0)
	{
		perror("statfs failed");
		exit(1);
	}

	printf("\n--- Using statvfs() ---\n");
	printf("Block size (f_bsize): %lu\n", svfs.f_bsize);
	printf("Fragment size (f_frsize): %lu\n", svfs.f_frsize);
	printf("Total blocks (f_blocks): %lu\n", svfs.f_blocks);
	printf("Free blocks (f_bfree): %lu\n", svfs.f_bfree);
	printf("Available blocks (f_bavail): %lu\n", svfs.f_bavail);
	printf("Total inodes (f_files): %lu\n", svfs.f_files);
	printf("Free inodes (f_free): %lu\n", svfs.f_bfree);

	printf("\n--- Using statfs() ---\n");
	printf("Block size (f_bsize): %lu\n", sfs.f_bsize);
	printf("Total blocks (f_blocks): %lu\n", sfs.f_blocks);
	printf("Free blocs (f_bfree): %lu\n", sfs.f_bfree);
	printf("Available blocks (f_bavail): %lu\n", sfs.f_bavail);
	printf("Total inodes (f_files): %lu\n", sfs.f_files);
	printf("Free inodes (f_ffree): %lu\n", sfs.f_ffree);
	printf("Filesystem type (f_type): %lx\n", (unsigned long) sfs.f_type);

	return 0;
}
