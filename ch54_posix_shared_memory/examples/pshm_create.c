#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include "tlpi_hdr.h"

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s [-cx] name size [octal-perms]\n", progName);
	fprintf(stderr, "	-c	Create shared memory (O_CREAT)\n");
	fprintf(stderr, "	-x	Create exclusively (O_EXCL)\n");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	int flags, opt, fd;
	mode_t perms;
	size_t size;
	void *addr;

	flags = O_RDWR;

	//parse cmd-line options
	while ((opt = getopt(argc, argv, "cx")) != -1)
	{
		switch (opt)
		{
			case 'c':
				flags |= O_CREAT;
				break;

			case 'x':
				flags |= O_EXCL;
				break;

			default:
				usageError(argv[0]);
		}
	}

	//verify we have at least name and size arg
	if (optind + 1 >= argc)
		usageError(argv[0]);

	//convert size arg to number
	size = getLong(argv[optind + 1], GN_ANY_BASE, "size");

	//get perms: use default or user specified octal value
	perms = (argc <= optind + 2) ? (S_IRUSR | S_IWUSR) :
		getLong(argv[optind + 2], GN_BASE_8, "octal-perms");

	
	//create shared memory object
	fd = shm_open(argv[optind], flags, perms);
	if (fd == -1)
		errExit("shm_open");

	//set the size of the shm obj
	if (ftruncate(fd, size) == -1)
		errExit("ftruncate");

	//map shared memory into process address space
	addr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (addr == MAP_FAILED)
		errExit("mmap");

	printf("Successfully created shared memory object '%s'\n", argv[optind]);
	printf("Shared memory mapped at address: %p\n", addr);
	printf("Size: %zu bytes, permissions: %o\n", size, perms);

	exit(EXIT_SUCCESS);
}








	
			
