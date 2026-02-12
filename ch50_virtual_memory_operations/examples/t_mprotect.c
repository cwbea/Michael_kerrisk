#define _DEFAULT_SOURCE
#include <sys/mman.h>
#include "tlpi_hdr.h"

#define LEN (1024 * 1024)  //1MB mapping
#define SHELL_FMT "cat /proc/%ld/maps | grep zero"
#define CMD_SIZE (sizeof(SHELL_FMT) + 20) //extra for PID string
					  

int main(void)
{
	char cmd[CMD_SIZE];
	char *addr;

	//create anonymous mapping with no access
	addr = mmap(NULL, LEN, PROT_NONE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
	if (addr == MAP_FAILED)
		errExit("mmap");

	printf("Before mprotect()\n");
	snprintf(cmd, CMD_SIZE, SHELL_FMT, (long) getpid());
	system(cmd);

	//now change protection to read/write
	if (mprotect(addr, LEN, PROT_READ | PROT_WRITE) == -1)
		errExit("mprotect");

	printf("After mprotect()\n");
	system(cmd);

	exit(EXIT_SUCCESS);
}


