#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <signal.h>

void handle_sigalrm(int sig)
{
	const char msg[] = "\nSignal handler called!\n";
	write(STDOUT_FILENO, msg, sizeof(msg) - 1);
}

int main()
{
	struct sigaction sa;
	char buffer[100];
	char numbuf[30];
	ssize_t n;

	write(STDOUT_FILENO, "Demonstrating blocked system call interrupted by a"
			"signal\n", 60);

	//case 1: Without SA_RESTART
	
	write(STDOUT_FILENO, "\n- - - Case 1: No SA_RESTART - - -\n", 31);
	
	sa.sa_handler = handle_sigalrm;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGALRM, &sa, NULL);

	alarm(3);

	write(STDOUT_FILENO, "Waiting for input (read will be blocked)...\n", 44);
	
	n = read(STDIN_FILENO, buffer, sizeof(buffer));
	if (n == -1)
	{
		if (errno == EINTR)
		{
			write(STDOUT_FILENO, "Read was interrupted by signal!"
					"errno = EINTR\n", 46);
		}
		else
		{
			perror("read");
		}
	}
	else
	{
		write(STDOUT_FILENO, "Read returned some bytes\n", 25);
		int len = snprintf(numbuf, sizeof(numbuf), "%zd", n);
		write(STDOUT_FILENO, numbuf, len);
		write(STDOUT_FILENO, " bytes: ", 8);
		write(STDOUT_FILENO, buffer, n);
		write(STDOUT_FILENO, "\n", 1);
	}

	//Case 2: with SA_RESTART
	
	write(STDOUT_FILENO, "\n- - - Case 2: With SA_RESTART - - -\n", 32);

	sa.sa_handler = handle_sigalrm;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sigaction(SIGALRM, &sa, NULL);

	alarm(3);

	write(STDOUT_FILENO, "Waiting for input again (read will be blocked)...\n",
			52);

	n = read(STDIN_FILENO, buffer, sizeof(buffer));
	if (n == -1)
	{
		if (errno == EINTR)
		{
			write(STDOUT_FILENO, "Read was interrupted by signal!"
					"errno = EINTR\n", 46);
		}
		else
		{
			perror("read");
		}
	}
	else
	{
		write(STDOUT_FILENO, "Read returned some bytes\n", 25);
		int len = snprintf(numbuf, sizeof(numbuf), "%zd", n);
		write(STDOUT_FILENO, numbuf, len);
		write(STDOUT_FILENO, " bytes: ", 8);
		write(STDOUT_FILENO, buffer, n);
		write(STDOUT_FILENO, "\n", 1);
	}

	return 0;
}
	
