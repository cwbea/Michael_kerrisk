#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

static void sigsegvHandler(int sig, siginfo_t *info, void *ucontext)
{
	(void)ucontext;

	char buf[128];
	int len;

	len = snprintf(buf, sizeof(buf), "Handler: caught signal %d\n"
			"Faulting address: %p\n", sig, info->si_addr);

	if (len > 0)
	{
		write(STDERR_FILENO, buf, len);
	}

	_exit(EXIT_FAILURE);
}

static void overflowStack(int depth)
{
	char bigArray[100000];
	printf("Recursion %4d - frame buffer near %p\n", depth, (void *)&bigArray);

	if (depth < 100)
	overflowStack(depth + 1);
}

int main(void)
{
	stack_t sigstack;
	struct sigaction sa;
	int mainVar;

	printf("Main: a stack address near %p\n", (void *)&mainVar);

	sigstack.ss_sp = malloc(SIGSTKSZ);
	if (sigstack.ss_sp == NULL)
	{
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	sigstack.ss_size = SIGSTKSZ;
	sigstack.ss_flags = 0;

	if (sigaltstack(&sigstack, NULL) == -1)
	{
		perror("sigaltstack");
		exit(EXIT_FAILURE);
	}

	printf("Alternate stack allocated at %p (heap end approx %p)\n",
			sigstack.ss_sp, (char *)sbrk(0) - 1);

	memset(&sa, 0, sizeof(sa));
	sa.sa_sigaction = sigsegvHandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_ONSTACK | SA_SIGINFO;

	if (sigaction(SIGSEGV, &sa, NULL) == -1)
	{
		perror("sigaction");
		exit(EXIT_FAILURE);
	}

	overflowStack(1);

	return 0;
}


