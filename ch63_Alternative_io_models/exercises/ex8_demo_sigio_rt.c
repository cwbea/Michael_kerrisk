#define _GNU_SOURCE

#include <signal.h>
#include <ctype.h>
#include <fcntl.h>
#include <string.h>
#include <termios.h>
#include <stdbool.h>
#include <errno.h>
#include "tty_functions.h"
#include "tlpi_hdr.h"

#define IO_SIGNAL (SIGRTMIN)

static volatile sig_atomic_t gotSig = 0;
static volatile sig_atomic_t lastFd = -1;
static volatile sig_atomic_t lastCode = -1;

//async-signalsafe integer to string converter
static void write_int(int val)
{
	char buf[16];
	int i = sizeof(buf) - 1; //position in buffer
	int neg = (val < 0);

	if (neg)
		val = -val;

	buf[i--] = '\0';

	//convert digits right to left
	do 
	{
		buf[i--] = '0' + (val % 10);
		val /= 10;
	} while (val > 0);

	if (neg)
		buf[i--] = '-';

	write(STDOUT_FILENO, &buf[i + 1], sizeof(buf) - i - 2);
}


static void sigHandler(int sig, siginfo_t *si, void *ucontext)
{
	(void)ucontext;

	gotSig = 1;
	lastFd = si->si_fd;
	lastCode = si->si_code;
	
	//signal header
	write(STDOUT_FILENO, "\nSignal ", sizeof("\nSignal ") - 1);
	write_int(sig);
	write(STDOUT_FILENO, "(SIGRTMIN+", sizeof("(SIGRTMIN+") - 1);
	write_int(sig - SIGRTMIN);
	write(STDOUT_FILENO, ") received:\n", sizeof(") received:\n") - 1);

	//si_fd
	write(STDOUT_FILENO, "si_fd = ", sizeof("si_fd = ") - 1);
	write_int(si->si_fd);
	write(STDOUT_FILENO, "\n", sizeof("\n"));

	//si_code
	write(STDOUT_FILENO, "si_code = ", sizeof("si_code = ") - 1);
	write_int(si->si_code);

	switch(si->si_code)
	{
		case POLL_IN:
			write(STDOUT_FILENO, " (POLL_IN)\n", 11);
			break;

		case POLL_OUT:
			write(STDOUT_FILENO, " (POLL_OUT)\n", 12);
			break;

		case POLL_ERR:
			write(STDOUT_FILENO, " (POLL_ERR)\n", 12);
			break;

		case POLL_HUP:
			write(STDOUT_FILENO, " (POLL_HUP)\n", 12);
			break;

		default:
			write(STDOUT_FILENO, " (unknown)\n", 11);
			break;
	}
}
	

int main()
{
	int flags, j, cnt;
	struct termios origTermios;
	char ch;
	bool done;
	struct sigaction sa;

	//which real-time signal we use
	printf("Using realtime signal SIGRTMIN+%d (signal %d)\n", 
		IO_SIGNAL - SIGRTMIN, IO_SIGNAL);

	printf("Type characters; '#' to exit\n\n");

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART | SA_SIGINFO;
	sa.sa_sigaction = sigHandler;
	if (sigaction(IO_SIGNAL, &sa, NULL) == -1)
		errExit("sigaction");

	if (fcntl(STDIN_FILENO, F_SETOWN, getpid()) == -1)
		errExit("fcntl(F_SETOWN)");

	if (fcntl(STDIN_FILENO, F_SETSIG, IO_SIGNAL) == -1)
		errExit("fcntl(F_SETSIG)");

	flags = fcntl(STDIN_FILENO, F_GETFL);
	if (flags == -1)
		errExit("fcntl(F_GETFL)");

	//O_ASYNC  enables signal-driven I/O
	if (fcntl(STDIN_FILENO, F_SETFL, flags | O_ASYNC | O_NONBLOCK) == -1)
		errExit("fcntl(F_SETFL)");

	if (ttySetCbreak(STDIN_FILENO, &origTermios) == -1)
		errExit("ttySetCbreak");

	for (done = false, cnt = 0; !done; cnt++)
	{
		for (j = 0; j < 1000000000; j++)
			continue;

		if (gotSig)
		{
			while (read(STDIN_FILENO, &ch, 1) > 0 && !done)
			{
				printf("cnt=%d; read '%c' (0x%02x)\n", cnt,
				       isprint((unsigned char)ch) ? ch : '?',
				       (unsigned char)ch);

				done = (ch == '#');
			}

			gotSig = 0;
		}
	}

	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &origTermios) == -1)
		errExit("tcsetattr");

	printf("\nExiting.\n");

	exit(EXIT_SUCCESS);
}




	



	



	




