#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <signal.h>

#define PASS_MAX 128

static char password[PASS_MAX + 1];

char *my_getpass(const char *prompt)
{
	int tty_fd;
	struct termios orig_termios;
	struct termios new_termios;
	ssize_t nread;
	size_t i;
	char ch;
	char *ret = NULL;

	tty_fd = open("/dev/tty", O_RDWR);
	if (tty_fd == -1)
		return NULL;

	if (tcgetattr(tty_fd, &orig_termios) == -1)
	{
		close(tty_fd);
		return NULL;
	}

	new_termios = orig_termios;
	new_termios.c_lflag &= ~ECHO;

	if (tcsetattr(tty_fd, TCSAFLUSH, &new_termios) == -1)
	{
		close(tty_fd);
		return NULL;
	}

	if (prompt != NULL)
	{
		(void)write(tty_fd, prompt, strlen(prompt));
	}

	i = 0;

	while (i < PASS_MAX)
	{
		nread = read(tty_fd, &ch, 1);
		if (nread <= 0)
			break;

		if (ch == '\n')
			break;

		password[i] = ch;
		i++;
	}

	password[i] = '\0';

	ret = password;

	//the user pressed enter but echo is off
	//write a newline so the cursor moves to the next line
	(void)write(tty_fd, "\n", 1);

	//restore original terminal settings(with echo enabled)
	if (tcsetattr(tty_fd, TCSAFLUSH, &orig_termios) == -1)
	{
		ret = NULL;
	}

	close(tty_fd);

	return ret;
}

int main(void)
{
	char *pass;

	pass = my_getpass("Enter password: ");
	if (pass != NULL)
	{
		printf("You entered: %s\n", pass);
		printf("Length: %zu characters\n", strlen(pass));
	}
	else
	{
		printf("Failed to read password\n");
	}

	exit(EXIT_SUCCESS);
}
