#define _XOPEN_SOURCE 600
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <setjmp.h>
#include <unistd.h>

static jmp_buf env_setjmp;
static sigjmp_buf env_sigsetjmp;

static int use_sigsetjmp = 0;

static void handler(int sig)
{
	if (use_sigsetjmp)
	{
		printf("Handler: using siglongjmp()...\n");
		siglongjmp(env_sigsetjmp, 1);
	}
	else
	{
		printf("Handler: using longjmp()...\n");
		longjmp(env_setjmp, 1);
	}
}


int main(void)
{
	struct sigaction sa;
	sigset_t blockMask;

	sa.sa_handler = handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGALRM, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	sigemptyset(&blockMask);
	sigaddset(&blockMask, SIGINT);
	if (sigprocmask(SIG_BLOCK, &blockMask, NULL) == -1)
	{
		perror("sigprocmask");
		exit(EXIT_FAILURE);
	}

	printf("SIGINT is now blocked in main\n");

	//Test1: setjmp/longjmp
	
	if (setjmp(env_setjmp) == 0)
	{
		printf("\n[TEST 1: setjmp/longjmp]\n");
		alarm(1);
		pause();
	}
	else
	{
		sigset_t currMask;
		sigprocmask(0, NULL, &currMask);
		printf("Back in main after longjmp. Is SIGINT blocked? %s\n",
				sigismember(&currMask, SIGINT) ? "YES" : "NO" 
				"(oops!)");
	}

	//Test2: sigsetjmp/siglongjmp
	
	use_sigsetjmp = 1;
	if (sigsetjmp(env_sigsetjmp, 1) == 0)
	{
		printf("\n[TEST 2: sigsetjmp/siglongjmp]\n");
		alarm(1);
		pause();
	}
	else
	{
		sigset_t currMask;
		sigprocmask(0, NULL, &currMask);
		printf("Back in main after siglongjmp. Is SIGINT blocked? %s\n",
				sigismember(&currMask, SIGINT) ? "YES(correct)"
				: "NO");
	}

	return 0;
}


