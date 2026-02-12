#include <termios.h>
#include <errno.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int my_isatty(int fd)
{
	struct termios term;

	if (tcgetattr(fd, &term) == -1)
	{
		return 0;
	}

	return 1;
}

int main()
{
	if (my_isatty(STDIN_FILENO))
		printf("It is a terminal\n");
	else
		printf("It is not a terminal\n");

	exit(EXIT_SUCCESS);
}
