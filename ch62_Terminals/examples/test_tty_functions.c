#include <termios.h>
#include <signal.h>
#include <ctype.h>
#include "tty_functions.h"
#include "tlpi_hdr.h"

static struct termios userTermios;

//signal handler function: gracefully restore terminal and exit
static void handler(int sig)
{
	(void) sig;
	
	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &userTermios) == -1)
		errExit("tcsetattr");
	_exit(EXIT_SUCCESS);
}

//signal handler for SIGSTP (ctrl+z) - handles process suspension gracefully
static void tstpHandler(int sig)
{
	(void) sig;

	struct termios ourTermios;
	sigset_t tstpMask, prevMask;
	struct sigaction sa;
	int savedErrno;
	
	savedErrno = errno;

	if (tcgetattr(STDIN_FILENO, &ourTermios) == -1)
		errExit("tcgetattr");

	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &userTermios) == -1)
		errExit("tcsetattr");

	if (signal(SIGTSTP, SIG_DFL) == SIG_ERR)
		errExit("signal");
	
	raise(SIGTSTP);

	sigemptyset(&tstpMask);
	sigaddset(&tstpMask, SIGTSTP);

	if (sigprocmask(SIG_UNBLOCK, &tstpMask, &prevMask) == -1)
		errExit("sigprocmask");

	//execution resumes after SIGCONT
	
	if (sigprocmask(SIG_SETMASK, &prevMask, NULL) == -1)
		errExit("sigprocmask");

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	sa.sa_handler = tstpHandler;

	//re-register our custom SIGTSTP handler for future ctrl+z presses
	if (sigaction(SIGTSTP, &sa, NULL) == -1)
		errExit("sigaction");


	//user may have changed terminal settings while we were stopped;
	//save the settings so we can restore them later
	
	if (tcgetattr(STDIN_FILENO, &userTermios) == -1)
		errExit("tcgetattr");

	//restore
	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &ourTermios) == -1)
		errExit("tcsetattr");

	errno = savedErrno;
}


int main(int argc, char *argv[])
{
	(void) argv;

	char ch;
	struct sigaction sa, prev;
	ssize_t n;

	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;

	if (argc > 1)
	{
		//use cbreak mode
		if (ttySetCbreak(STDIN_FILENO, &userTermios) == -1)
			errExit("ttySetCbreak");

		//Terminal special characters can generate signals in cbreak mode.
		//Catch them so that we can adjust the terminal mode.
		//We establish handlers only if the signals are not being ignored.

		sa.sa_handler = handler;

		//check if SIGQUIT is being ignored
		if (sigaction(SIGQUIT, NULL, &prev) == -1)
			errExit("sigaction");

		//install our handler if SIGQUIT is not currently being ignored
		if (prev.sa_handler != SIG_IGN)
			if (sigaction(SIGQUIT, &sa, NULL) == -1)
				errExit("sigaction");

		if (sigaction(SIGINT, NULL, &prev) == -1)
			errExit("sigaction");

		if (prev.sa_handler != SIG_IGN)
			if (sigaction(SIGINT, &sa, NULL) == -1)
				errExit("sigaction");

		sa.sa_handler = tstpHandler;

		if (sigaction(SIGTSTP, NULL, &prev) == -1)
			errExit("sigaction");

		if (prev.sa_handler != SIG_IGN)
			if (sigaction(SIGTSTP, &sa, NULL) == -1)
				errExit("sigaction");
	}
	else
	{
		//use raw mode
		if (ttySetRaw(STDIN_FILENO, &userTermios) == -1)
			errExit("ttySetRaw");
	}

	//set handler for SIGTERM
	sa.sa_handler = handler;

	if (sigaction(SIGTERM, &sa, NULL) == -1)
		errExit("sigaction");

	setbuf(stdout, NULL);

	for (;;)
	{
		n = read(STDIN_FILENO, &ch, 1);
		if (n == -1)
		{
			errMsg("read");
			break;
		}

		if (n == 0)
			break;

		if (isalpha((unsigned char) ch))
			putchar(tolower((unsigned char) ch));

		else if (ch == '\n' || ch == '\r')
			putchar(ch);

		else if (iscntrl((unsigned char) ch))
			printf("^%c", ch^64);

		else
			putchar('*');

		if (ch == 'q')
			break;
	}

	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &userTermios) == -1)
		errExit("tcsetattr");

	exit(EXIT_SUCCESS);
}
	

