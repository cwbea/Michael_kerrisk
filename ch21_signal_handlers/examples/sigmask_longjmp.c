#define _GNU_SOURCE

#include <string.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static volatile sig_atomic_t jumpReady = 0;

#ifdef USE_SIGSETJMP
	static sigjmp_buf jumpBufferSig;
#else
	static jmp_buf jumpBuffer;
#endif

static void signalHandler(int sig)
{
	printf("Received signal %d (%s)\n", sig, strsignal(sig));

	if (!jumpReady)
	{
		printf("Jump buffer not set yet, returning normally\n");
		return;
	}

#ifdef USE_SIGSETJMP
	siglongjmp(jumpBufferSig, 1);
#else
	longjmp(jumpBuffer, 1);
#endif
}


int main(void)
{
	struct sigaction action;

	action.sa_handler = signalHandler;
	action.sa_flags = 0;
	sigemptyset(&action.sa_mask);

	if (sigaction(SIGINT, &action, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

#ifdef USE_SIGSETJMP
	printf("Calling sigsetjmp()\n");

	if (sigsetjmp(jumpBufferSig, 1) == 0)
#else
		printf("Calling setjmp()\n");


	if (setjmp(jumpBuffer) == 0)
#endif
	{
		jumpReady = 1;
	}

	else
	{
		printf("Back in main after jumping from handler!\n");
	}

	for (;;)
		pause();

	return 0;
}
