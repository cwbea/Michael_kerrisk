#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

static void error_exit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

static void sigsegv_handler(int signum)
{
	(void) signum;

	//int handler_local;

	const char msg[] = "Handler: caught SIGSEGV on alternate stack\n";

	write(STDERR_FILENO, msg, sizeof(msg) - 1);

	_exit(EXIT_FAILURE);
}

static void overflow_stack(int call_depth)
{
	char large_buffer[100000];

	printf("Recursion %4d - frame buffer near %p\n",
			call_depth, (void *)&large_buffer[0]);

	if (call_depth < 100)
		overflow_stack(call_depth + 1);
}

int main(void)
{
	stack_t altstack;
	struct sigaction sa;
	int main_local;

	printf("Main: a stack address near %p\n", (void *)&main_local);

	altstack.ss_sp = malloc(SIGSTKSZ);
	if (altstack.ss_sp == NULL)
		error_exit("malloc alt stack");

	altstack.ss_size = SIGSTKSZ;
	altstack.ss_flags = 0;

	if (sigaltstack(&altstack, NULL) == -1)
		error_exit("sigaltstack");

	printf("Alternate stack allocated at %p (heap end approx %p)\n",
			altstack.ss_sp, (void *) ((char *)sbrk(0) - 1));

	memset(&sa, 0, sizeof(sa));

	sa.sa_handler = sigsegv_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_ONSTACK;

	if (sigaction(SIGSEGV, &sa, NULL) == -1)
		error_exit("sigaction SIGSEGV");

	overflow_stack(1);

	free(altstack.ss_sp);

	return EXIT_SUCCESS;
}
	


