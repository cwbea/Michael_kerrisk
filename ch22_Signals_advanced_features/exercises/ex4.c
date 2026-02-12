#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>

//implement sigset()
void (*sigset(int sig, void (*handler)(int)))(int)
{
	struct sigaction new_action, old_action;

	new_action.sa_handler = handler;
	sigemptyset(&new_action.sa_mask);
	new_action.sa_flags = 0;

	if (sigaction(sig, &new_action, &old_action) == -1)
		return SIG_ERR;

	return old_action.sa_handler;
}


//implement sighold()
int sighold(int sig)
{
	sigset_t mask;
	sigemptyset(&mask);
	sigaddset(&mask, sig);
	return sigprocmask(SIG_BLOCK, &mask, NULL);
}

//implement sigrelse()
int sigrelse(int sig)
{
	sigset_t mask;
	sigemptyset(&mask);
	sigaddset(&mask, sig);
	return sigprocmask(SIG_UNBLOCK, &mask, NULL);
}

//implement sigignore()
int sigignore(int sig)
{
	struct sigaction action;
	action.sa_handler = SIG_IGN;
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0;
	return sigactio(sig, &action, NULL);
}

//implement sigpause()
int sigpause(int sig)
{
	sigset_t mask;

	sigprocmask(SIG_BLOCK, NULL, &mask);
	sigdelset(&mask, sig);

	return sigsuspend(&mask);
}
