#define _DEFAULT_SOURCE

#include <sys/mman.h>
#include "tlpi_hdr.h"

static void displayMincore(char *addr, size_t length)
{
	unsigned char *vec;
	long pageSize = sysconf(_SC_PAGESIZE);
	long numPages = (length + pageSize - 1) / pageSize;

	vec = malloc(numPages);
	if (vec == NULL)
		errExit("malloc");

	if (mincore(addr, length, vec) == -1)
		errExit("mincore");

	for (long j = 0; j < numPages; j++)
	{
		if (j % 64 == 0)
			printf("%s%10p: ", j == 0 ? "" : "\n", addr + (j * pageSize));

		printf("%c", (vec[j] & 1) ? '*' : '.');
	}

	printf("\n");
	free(vec);
}

int main(int /*argc*/, char *argv[])
{
	long pageSize = sysconf(_SC_PAGESIZE);
	if (pageSize == -1)
		errExit("sysconf");

	size_t len = getInt(argv[1], GN_GT_0, "num-pages") * pageSize;

	char *addr = mmap(NULL, len, PROT_READ, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
	if (addr == MAP_FAILED)
		errExit("mmap");

	printf("Allocated %ld bytes starting at %p\n", (long)len, addr);

	printf("Before mlock:\n");
	displayMincore(addr, len);

	long stepSize = getInt(argv[2], GN_GT_0, "lock-page-step") * pageSize;
	size_t lockLen = getInt(argv[3], GN_GT_0, "lock-page-len") * pageSize;

	//lock pages in steps across the mapped region
	for (long j = 0; j + lockLen <= len; j += stepSize)
	{
		if (mlock(addr + j, lockLen) == -1)
			errExit("mlock");
	}

	printf("After mlock:\n");
	displayMincore(addr, len);

	exit(EXIT_SUCCESS);
}
	
	
