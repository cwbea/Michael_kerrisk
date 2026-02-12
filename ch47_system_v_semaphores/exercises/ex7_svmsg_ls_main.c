#include <stdio.h>
#include <stdlib.h>
#include "ex7_svmsg_ls.h"


int main(void)
{
	printf("Listing all semaphore sets on the system:\n\n");
	listSemaphores();
	exit(EXIT_SUCCESS);
}
