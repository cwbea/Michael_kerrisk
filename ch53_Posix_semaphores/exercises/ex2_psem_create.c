#include <semaphore.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "tlpi_hdr.h"

static void usageError(const char *progName)
{
	fprintf(stderr, "Usage: %s [-cx] name [octal-perms] [value]]\n", progName);
	fprintf(stderr, "  -c	Create semaphore (O_CREAT)\n");
	fprintf(stderr, "  -x	Create exclusively (O_EXCL)\n");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	int flags, opt;
	mode_t perms;
	unsigned int value;
	sem_t *sem;  //pointer to semaphore object

	flags = 0;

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

	if (optind >= argc)
		usageError(argv[0]);

	//parse optional arguments with default
	//argv[optind] = semaphore name (required)
	//argv[optind + 1] = perms (optional, default: 0600)
	//argv[optind + 2] = initial value (optional, default: 0)
	
	perms = (argc <= optind + 1) ? (S_IRUSR | S_IWUSR) : 
		getInt(argv[optind + 1], GN_BASE_8, "octal-perms");

	value = (argc <= optind + 2) ? 0 : getInt(argv[optind + 2], 0, "value");

	printf("Semaphore name: %s\n", argv[optind]);
	printf("Permissions: 0%o\n", perms);
	printf("Initial value: %u\n", value);

	//create or open NAMED semaphore
	sem = sem_open(argv[optind], flags, perms, value);
	if (sem == SEM_FAILED)
		errExit("sem_open");

	exit(EXIT_SUCCESS);
}








