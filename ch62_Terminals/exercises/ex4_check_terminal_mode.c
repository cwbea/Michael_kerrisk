#include <termios.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

int main(void)
{
	struct termios term;

	if (!isatty(STDIN_FILENO))
	{
		fprintf(stderr, "Standard input is not a terminal\n");
		exit(EXIT_FAILURE);
	}

	if (tcgetattr(STDIN_FILENO, &term) == -1)
	{
		perror("tcgetattr");
		exit(EXIT_FAILURE);
	}

	if (term.c_lflag & ICANON)
	{
		printf("Terminal is in CANONICAL mode\n");
		printf("\n");
		printf("Canonical mode characteristics:\n");
		printf("Input is processed line by line\n");
		printf("Line editing is enabled (backspace, delete, etc.)\n");
		printf("read() blocks until a complete line is entered\n");
		printf("MIN and TIME values are not used\n");
	}
	else
	{
		printf("Terminal is in NONCANONICAL mode\n");
		printf("\n");
		printf("Noncanonical mode characteristics:\n");
		printf("Input is available immediately (character by character)\n");
		printf("No line editing\n");
		printf("MIN and TIME control read() behavior\n");
		printf("\n");
		printf("MIN and TIME values:\n");
		printf("MIN = %d", term.c_cc[VMIN]);
		printf("(minimum bytes for read() to return)\n");
		printf("TIME = %d", term.c_cc[VTIME]);
		printf("(timeout in deciseconds = %.1f seconds)\n", 
				term.c_cc[VTIME] / 10.0);
		printf("\n");
		printf("Current behavior interpretation:\n");
		
		if (term.c_cc[VMIN] == 0 && term.c_cc[VTIME] == 0)
		{
			printf("MIN=0, TIME=0: polling read\n");
			printf("-> read() returns immediately with available data\n");
			printf("-> returns 0  if no data available (non-blocking)\n");
		}
		
		else if (term.c_cc[VMIN] > 0 && term.c_cc[VTIME] == 0)
		{
			printf("MIN>0, TIME=0: Blocking read\n");
			printf("-> read() blocks until at least %d byte(s) available\n",
					term.c_cc[VMIN]);
		}

		else if (term.c_cc[VMIN] == 0 && term.c_cc[VTIME] > 0)
		{
			printf("MIN=0, TIME>0: Timed read\n");
			printf("->read(0 returns when data available OR timeout\n");
			printf("->Timeout: %.1f seconds\n", term.c_cc[VTIME] / 10.0);
			printf("->Returns 0 if timeout expires with no data\n");
		}

		else
		{
			printf("MIN>0, TIME>0: Read with interbyte timeout\n");
			printf("->Timer starts after first byte received\n");
			printf("->read() returns when %d bytes received OR timeout\n",
					term.c_cc[VMIN]);
			printf("->Interbyte timeout: %.1f seconds\n",
				       term.c_cc[VTIME] / 10.0);
		}
	}

	printf("\n");
	printf("Other relevant flags:\n");
	printf("ECHO = %s", (term.c_lflag & ECHO) ? "ON" : "OFF");
	printf("(echo typed characters)\n");
	printf("ECHOE = %s", (term.c_lflag & ECHOE) ? "ON" : "OFF");
	printf("(echo erase character as backspace)\n");
	printf("ISIG = %s", (term.c_lflag &ISIG) ? "ON" : "OFF");
	printf("(enable signal characters)\n");
	printf("IEXTEN = %s", (term.c_lflag & IEXTEN) ? "ON" : "OFF");
	printf("(extended input processing)\n");

	return EXIT_SUCCESS;
}




