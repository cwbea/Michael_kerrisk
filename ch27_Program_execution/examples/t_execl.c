#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
	printf("Initial value of USER: %s\n", getenv("USER"));

	if (putenv("USER=britta") != 0)
	{
		perror("putenv");
		exit(EXIT_FAILURE);
	}

	execl("/usr/bin/printenv", "printenv", "USER", "SHELL", (char *) NULL);

	perror("execl");
	exit(EXIT_FAILURE);
}
